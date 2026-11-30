#include "text/message_data.h"
#include "config.h"

#if ENABLE_MM_TITLE_CARDS

DEFINE_MESSAGE(0x8000, TEXTBOX_TYPE_BLACK, TEXTBOX_POS_VARIABLE,
MSG(/* MISSING */)
,
MSG("Example Scene")
,
MSG(/* MISSING */)
,
MSG(/* MISSING */)
)

DEFINE_MESSAGE(0x9000, TEXTBOX_TYPE_BLACK, TEXTBOX_POS_VARIABLE,
MSG(/* MISSING */)
,
MSG("Undefined Scene")
,
MSG(/* MISSING */)
,
MSG(/* MISSING */)
)

#endif

DEFINE_MESSAGE(0x7200, TEXTBOX_TYPE_BLACK, TEXTBOX_POS_VARIABLE,
MSG(/* MISSING */)
,
MSG(
    "Link? What a coincidence."

    BOX_BREAK

    "I am here on official business\n"
    "on behalf of the Royal Family."

    BOX_BREAK

    "I trust everything here is\n"
    "in accordance with Hyrulean law."
)
,
MSG(/* MISSING */)
,
MSG(/* MISSING */)
)

DEFINE_MESSAGE(0x7210, TEXTBOX_TYPE_BLACK, TEXTBOX_POS_VARIABLE,
MSG(/* MISSING */)
,
MSG(
    "Well, well. Look who it is."

    BOX_BREAK

    "Have you come to impress me\n"
    "with your puzzle-solving skills?"
)
,
MSG(/* MISSING */)
,
MSG(/* MISSING */)
)

DEFINE_MESSAGE(0x7220, TEXTBOX_TYPE_BLACK, TEXTBOX_POS_VARIABLE,
MSG(/* MISSING */)
,
MSG(
    "Hey, fairy boy!"

    BOX_BREAK

    "I thought I'd take a little\n"
    "break from the ranch."
)
,
MSG(/* MISSING */)
,
MSG(/* MISSING */)
)

DEFINE_MESSAGE(0x7500, TEXTBOX_TYPE_BLUE, TEXTBOX_POS_VARIABLE,
MSG(/* MISSING */)
,
MSG(
QUICKTEXT_ENABLE
COLOR(LIGHTBLUE)
"Basic Principles of Zoraban\n"
COLOR(DEFAULT)
"First Principle - Blocks and Goals"
QUICKTEXT_DISABLE
BOX_BREAK

QUICKTEXT_ENABLE
"In classic "
COLOR(RED)
"Sokoban"
COLOR(DEFAULT)
", the objective is\n"
"to push "
COLOR(RED)
"blocks"
COLOR(DEFAULT)
" onto "
COLOR(RED)
"goals"
COLOR(DEFAULT)
"."
QUICKTEXT_DISABLE
BOX_BREAK

QUICKTEXT_ENABLE
"In "
COLOR(RED)
"Zoraban"
COLOR(DEFAULT)
", the goals\n"
"are "
COLOR(RED)
"switches"
COLOR(DEFAULT)
"."
QUICKTEXT_DISABLE
BOX_BREAK

QUICKTEXT_ENABLE
"To open the door to the next\n"
"room, push the block onto\n"
"the switch."
QUICKTEXT_DISABLE
)
,
MSG(/* MISSING */)
,
MSG(/* MISSING */)
)

DEFINE_MESSAGE(0x7600, TEXTBOX_TYPE_BLACK, TEXTBOX_POS_VARIABLE,
MSG(/* MISSING */)
,
MSG(
    SFX(NA_SE_VO_ZORABAN_GIRL_GREETING)
    "Well, hello there, handsome!"

    TEXTID(0x7601)
)
,
MSG(/* MISSING */)
,
MSG(/* MISSING */)
)

DEFINE_MESSAGE(0x7601, TEXTBOX_TYPE_BLACK, TEXTBOX_POS_VARIABLE,
MSG(/* MISSING */)
,
MSG(
    SFX(NA_SE_VO_ZORABAN_GIRL_EXCITED)
    "Are you here to play Zoraban?\n"
    "How wonderful!"

    TEXTID(0x7602)
)
,
MSG(/* MISSING */)
,
MSG(/* MISSING */)
)

DEFINE_MESSAGE(0x7602, TEXTBOX_TYPE_BLACK, TEXTBOX_POS_VARIABLE,
MSG(/* MISSING */)
,
MSG(
    SFX(NA_SE_VO_ZORABAN_GIRL_ANNOYED)
    "Oh, but please don't break\n"
    "anything. I'm tired of cleaning."

    TEXTID(0x7603)
)
,
MSG(/* MISSING */)
,
MSG(/* MISSING */)
)

DEFINE_MESSAGE(0x7603, TEXTBOX_TYPE_BLACK, TEXTBOX_POS_VARIABLE,
MSG(/* MISSING */)
,
MSG(
    SFX(NA_SE_VO_ZORABAN_GIRL_GIGGLE)
    "Unless you're planning to\n"
    "help me clean up, of course."
)
,
MSG(/* MISSING */)
,
MSG(/* MISSING */)
)

/*
 * The following two messages should be kept last and in this order.
 * Message 0xFFFD must be last to not break the message debugger (see R_MESSAGE_DEBUGGER_TEXTID).
 * Message 0xFFFC must be immediately before message 0xFFFD to not break Font_LoadOrderedFont.
 */
DEFINE_MESSAGE_FFFC(0xFFFC, TEXTBOX_TYPE_BLACK, TEXTBOX_POS_VARIABLE,
MSG(
"０１２３４５６７８９あいうえおかきくけこ\n"
"さしすせそたちつてとなにぬねのはひふへほ\n"
"まみむめもやゆよらりるれろわをんぁぃぅぇ\n"
"ぉっゃゅょがぎぐげござじずぜぞだぢづでど\n"
"ばびぶべぼぱぴぷぺぽアイウエオカキクケコ\n"
"サシスセソタチツテトナニヌネノハヒフヘホ\n"
"マミムメモヤユヨラリルレロワヲンァィゥェ\n"
"ォッャュョガギグゲゴザジズゼゾダヂヅデド\n"
"バビブベボパピプペポヴＡＢＣＤＥＦＧＨＩ\n"
"ＪＫＬＭＮＯＰＱＲＳＴＵＶＷＸＹＺａｂｃ\n"
"ｄｅｆｇｈｉｊｋｌｍｎｏｐｑｒｓｔｕｖｗ\n"
"ｘｙｚ　┯？！：−（）゛゜，．／"
)
,
MSG(
"0123456789\n"
"ABCDEFGHIJKLMN\n"
"OPQRSTUVWXYZ\n"
"abcdefghijklmn\n"
"opqrstuvwxyz\n"
" -.\n"
)
,
MSG(/* UNUSED */)
,
MSG(/* UNUSED */)
)
DEFINE_MESSAGE(0xFFFD, TEXTBOX_TYPE_BLACK, TEXTBOX_POS_VARIABLE, MSG(), MSG(), MSG(), MSG())
