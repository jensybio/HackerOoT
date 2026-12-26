"""Run with python3 -m unittest discover -s tools/dialogue-editor."""
from pathlib import Path
import tempfile
import unittest
from unittest.mock import patch

from message_store import Conflict, write_messages


def change(key, text, new=True):
    code = (f'DEFINE_MESSAGE({key}, TEXTBOX_TYPE_BLUE, TEXTBOX_POS_VARIABLE,\n'
            f'MSG(/* MISSING */), MSG("{text}"), MSG(), MSG())')
    return dict(id=key, new=new, code=code)


class MessageStoreTests(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.header = Path(tmp.name) / "custom.h"
        self.vanilla = Path(tmp.name) / "vanilla.h"
        self.vanilla.write_text('DEFINE_MESSAGE(0x0100, ...)')
        self.first = change('0x7500', 'Old (text)')["code"]
        self.tail = ('/* Keep these last */\nDEFINE_MESSAGE_FFFC(0xFFFC, ...)\n'
                     'DEFINE_MESSAGE(0xFFFD, ...)\n')
        self.original = '#if TITLE\n#endif\n' + self.first + '\n' + self.tail
        self.header.write_bytes(self.original.encode())

    def save(self, *changes):
        return write_messages(self.header, self.vanilla, dict(source=self.original, changes=list(changes)))

    def test_batch(self):
        edited = change('0x7500', 'Changed', False)
        navi = change('0x0170', 'Hi')
        plaque = change('0x7510', 'Ice Path')
        result = self.save(plaque, edited, navi)
        self.assertEqual(result, self.original.replace(
            self.first, '\n\n'.join(c['code'] for c in (navi, edited, plaque))))
        self.assertEqual(result.encode(), self.header.read_bytes())

    def test_abort_entire_batch(self):
        for bad in (change('0x0100', 'Vanilla'), change('0xFFFD', 'End'),
                    change('0x7500', 'Duplicate'), change('0x7510', ' '),
                    change('0x7511', 'Outside")\n#include "bad')):
            with self.assertRaises((ValueError, StopIteration, Conflict)):
                self.save(change('0x0170', 'Hi'), bad)
            self.assertEqual(self.original.encode(), self.header.read_bytes())

    def test_conflict(self):
        self.header.write_text('External change')
        with self.assertRaises(Conflict):
            self.save(change('0x0170', 'Hi'))
        self.assertEqual(self.header.read_text(), 'External change')

    def test_interrupted_replace(self):
        with patch('message_store.os.replace', side_effect=OSError), self.assertRaises(OSError):
            self.save(change('0x0170', 'Hi'))
        self.assertEqual(self.original.encode(), self.header.read_bytes())
        self.assertFalse(list(self.header.parent.glob('.message_data.*')))
