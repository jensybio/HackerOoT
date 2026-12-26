"""Conservative, whole-batch updates for the HoB custom message header."""
import json
import os
import re
import stat
import tempfile
import threading

_LOCK = threading.Lock()
_TOKEN = re.compile(r'//[^\n]*|/\*[\s\S]*?\*/|"(?:\\.|[^"\\\n])*"|\w+|\S')
_ID = re.compile(r'0x[0-9A-Fa-f]{4}')
_RESERVED = {0x8000, 0x9000, 0xFFFC, 0xFFFD}
_RANGES = {0x01, 0x72, 0x75, 0x76, 0x77}


class Conflict(Exception):
    pass


def tokens(text):
    return [t for t in _TOKEN.finditer(text) if not t[0].startswith(('//', '/*'))]


def definitions(text):
    """Match balanced macros, ignoring parentheses in strings and comments."""
    found = {}
    stream = iter(tokens(text))
    for name in stream:
        if name[0] not in ('DEFINE_MESSAGE', 'DEFINE_MESSAGE_FFFC'):
            continue
        if next(stream)[0] != '(':
            raise ValueError
        key = next(stream)[0]
        if not _ID.fullmatch(key) or int(key, 16) in found:
            raise ValueError
        depth = 1
        for t in stream:
            depth += (t[0] == '(') - (t[0] == ')')
            if not depth:
                found[int(key, 16)] = (name.start(), t.end())
                break
        else:
            raise ValueError
    return found


def validate(code, number):
    """Accept the same four-slot English-only subset as the import panel."""
    if not isinstance(code, str) or re.search(r'\\\r?\n|\x00', code):
        raise ValueError
    stream = iter(t[0] for t in tokens(code))

    def expect(pattern):
        word = next(stream)
        if not re.fullmatch(pattern, word):
            raise ValueError
        return word

    expect('DEFINE_MESSAGE')
    expect(r'\(')
    if int(expect(_ID), 16) != number:
        raise ValueError
    expect(',')
    expect('TEXTBOX_TYPE_(BLACK|BLUE|WOODEN|OCARINA|NONE_BOTTOM|NONE_NO_SHADOW)')
    expect(',')
    expect('TEXTBOX_POS_(VARIABLE|TOP|MIDDLE|BOTTOM)')
    has_sound = False
    for slot in range(4):
        expect(',')
        expect('MSG')
        expect(r'\(')
        if slot != 1:
            expect(r'\)')
            continue
        content = False
        while True:
            word = next(stream)
            if word.startswith('"') and len(word) > 1:
                content |= bool(json.loads(word).strip())
            elif word in ('BOX_BREAK', ')', 'TEXTID'):
                if not content:
                    raise ValueError("En tekstside er tom.")
                if word == 'TEXTID':
                    expect(r'\(')
                    expect(_ID)
                    expect(r'\)')
                    expect(r'\)')
                if word != 'BOX_BREAK':
                    break
                content = False
            elif word == 'COLOR':
                expect(r'\(')
                expect('DEFAULT|RED|ADJUSTABLE|BLUE|LIGHTBLUE|PURPLE|YELLOW|BLACK')
                expect(r'\)')
            elif word == 'SFX' and not has_sound:
                has_sound = True
                expect(r'\(')
                expect(r'NA_SE_[A-Z0-9_]+|0x[0-9A-Fa-f]{4}')
                expect(r'\)')
            elif word not in ('QUICKTEXT_ENABLE', 'QUICKTEXT_DISABLE'):
                raise ValueError
    expect(r'\)')
    if next(stream, None) is not None or not code.endswith(')'):
        raise ValueError


def update(source, changes, vanilla):
    if not isinstance(changes, list) or not changes:
        raise ValueError
    spans = definitions(source)
    if list(spans)[-2:] != [0xFFFC, 0xFFFD]:
        raise ValueError("Kontroller sluttmeldingene 0xFFFC og 0xFFFD.")
    reserved = {int(x, 16) for x in re.findall(
        r'\bDEFINE_MESSAGE\w*\s*\(\s*(0[xX][\da-fA-F]+)', vanilla)}
    if not reserved:
        raise ValueError("Vanilla-indeksen er tom.")
    edits, additions, seen = [], {}, set()
    nl = '\r\n' if '\r\n' in source else '\n'
    custom = [n for n in spans if n not in _RESERVED]
    for item in changes:
        if not isinstance(item, dict) or not _ID.fullmatch(item['id']):
            raise ValueError
        n = int(item['id'], 16)
        if n in reserved or n in seen or n in _RESERVED:
            raise ValueError(f"ID 0x{n:04X} er opptatt eller reservert.")
        seen.add(n)
        code = item['code']
        validate(code, n)
        code = code.replace('\r\n', '\n').replace('\n', nl)
        if n in spans:
            a, b = spans[n]
            if item.get('new') is not False:
                raise Conflict
            edits.append((a, b, code))
        else:
            if item.get('new') is not True or n >> 8 not in _RANGES or not custom:
                raise ValueError
            # Insert after a predecessor, before comments belonging to the next ID.
            prev = max((x for x in custom if x < n), default=None)
            at = spans[prev][1] if prev is not None else spans[custom[0]][0]
            additions.setdefault((at, prev is None), []).append((n, code))
    for (at, first), batch in additions.items():
        gap = nl * 2
        content = gap.join(c for _, c in sorted(batch))
        edits.append((at, at, content + gap if first else gap + content))
    for a, b, code in sorted(edits, reverse=True):
        source = source[:a] + code + source[b:]
    if set(definitions(source)) != set(spans) | seen:
        raise ValueError
    return source


def write_messages(header, vanilla_path, data):
    with _LOCK:
        original = header.read_bytes()
        if original.decode('utf-8-sig') != data['source']:
            raise Conflict
        result = update(data['source'], data['changes'], vanilla_path.read_text(encoding='utf-8'))
        encoding = 'utf-8-sig' if original.startswith(b'\xef\xbb\xbf') else 'utf-8'
        fd, tmp = tempfile.mkstemp(dir=header.parent, prefix='.message_data.')
        try:
            with os.fdopen(fd, 'wb') as out:
                out.write(result.encode(encoding))
                out.flush()
                os.fsync(out.fileno())
            os.chmod(tmp, stat.S_IMODE(header.stat().st_mode))
            if header.read_bytes() != original:
                raise Conflict
            os.replace(tmp, header)
        finally:
            if os.path.exists(tmp):
                os.unlink(tmp)
        return result
