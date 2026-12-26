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

DEFINE_MESSAGE(0x0170, TEXTBOX_TYPE_BLUE, TEXTBOX_POS_VARIABLE,
MSG(/* MISSING */),
MSG(
"This is a classic puzzle.\nRead more about it on the plaque\nover there."
BOX_BREAK
"Blocks move a single square on\nsnow, but on ice, they slide until \nthey stop on snow or at an \nobstacle."
BOX_BREAK
"This romhack has support for\nmodern controls. Use the \nright " COLOR(LIGHTBLUE) "[Control-Pad]" COLOR(DEFAULT) " to move the camera."
BOX_BREAK
"Press the right " COLOR(LIGHTBLUE) "[Control-Pad]" COLOR(DEFAULT) " to see the\nenvironment from different \nperspectives."
BOX_BREAK
"Use a " COLOR(ADJUSTABLE) "Farore's Nut" COLOR(DEFAULT) " to reset blocks\nif you get stuck."
BOX_BREAK
"Because of the magic of " COLOR(PURPLE) "The Great\nFairy" COLOR(DEFAULT) ", you can jump to lower floors\nwithout taking fall damage."
BOX_BREAK
"You can climb up again, too!"
BOX_BREAK
"Find the switch and put a block\non top of it to solve the puzzle\nand proceed to the next area."
),
MSG(/* MISSING */),
MSG(/* MISSING */)
)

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

DEFINE_MESSAGE(0x7501, TEXTBOX_TYPE_BLUE, TEXTBOX_POS_VARIABLE,
MSG(/* MISSING */)
,
MSG(
QUICKTEXT_ENABLE
COLOR(LIGHTBLUE)
"Basic Principles of Zoraban\n"
COLOR(DEFAULT)
"Second Principle - Sliding Field"
QUICKTEXT_DISABLE
BOX_BREAK

QUICKTEXT_ENABLE
"The "
COLOR(RED)
"sliding field"
COLOR(DEFAULT)
" is surrounded by\n"
COLOR(RED)
"short ledges"
COLOR(DEFAULT)
"."
QUICKTEXT_DISABLE
BOX_BREAK

QUICKTEXT_ENABLE
"Short ledges will\n"
COLOR(RED)
"stop"
COLOR(DEFAULT)
" blocks."
QUICKTEXT_DISABLE
BOX_BREAK

QUICKTEXT_ENABLE
"Blocks cannot exit\n"
"the sliding field."
QUICKTEXT_DISABLE
)
,
MSG(/* MISSING */)
,
MSG(/* MISSING */)
)

DEFINE_MESSAGE(0x7502, TEXTBOX_TYPE_BLUE, TEXTBOX_POS_VARIABLE,
MSG(/* MISSING */)
,
MSG(
QUICKTEXT_ENABLE
COLOR(LIGHTBLUE)
"Basic Principles of Zoraban\n"
COLOR(DEFAULT)
"Third Principle - Irreversible States"
QUICKTEXT_DISABLE
BOX_BREAK

QUICKTEXT_ENABLE
"When blocks are pushed\n"
"toward "
COLOR(RED)
"tall ledges"
COLOR(DEFAULT)
", the puzzle\n"
"may enter an "
COLOR(RED)
"irreversible state"
COLOR(DEFAULT)
"."
QUICKTEXT_DISABLE
BOX_BREAK

QUICKTEXT_ENABLE
"Irreversible states render\n"
"the puzzle "
COLOR(RED)
"unsolvable"
COLOR(DEFAULT)
"."
QUICKTEXT_DISABLE
BOX_BREAK

QUICKTEXT_ENABLE
"To reset the puzzle, return\n"
"to the previous room, solve\n"
"its puzzle again, and\n"
"reenter this room..."
QUICKTEXT_DISABLE
BOX_BREAK

QUICKTEXT_ENABLE
"...or purchase a "
COLOR(RED)
"Piece of\n"
"Farore's Wind"
COLOR(DEFAULT)
" at the Zoraban\n"
"Shop to reset puzzles\n"
"to their "
COLOR(RED)
"initial states"
COLOR(DEFAULT)
"."
QUICKTEXT_DISABLE
)
,
MSG(/* MISSING */)
,
MSG(/* MISSING */)
)

DEFINE_MESSAGE(0x7503, TEXTBOX_TYPE_BLUE, TEXTBOX_POS_VARIABLE,
MSG(/* MISSING */)
,
MSG(
QUICKTEXT_ENABLE
COLOR(LIGHTBLUE)
"Basic Principles of Zoraban\n"
COLOR(DEFAULT)
"Fourth Principle - Sliding Behaviour"
QUICKTEXT_DISABLE
BOX_BREAK

QUICKTEXT_ENABLE
"In Zoraban, blocks will "
COLOR(RED)
"not\n"
"stop sliding"
COLOR(DEFAULT)
" until they\n"
"encounter an obstacle."
QUICKTEXT_DISABLE
BOX_BREAK

QUICKTEXT_ENABLE
"A single push can send\n"
"a block sliding over\n"
"long distances."
QUICKTEXT_DISABLE
)
,
MSG(/* MISSING */)
,
MSG(/* MISSING */)
)

DEFINE_MESSAGE(0x7504, TEXTBOX_TYPE_BLUE, TEXTBOX_POS_VARIABLE,
MSG(/* MISSING */)
,
MSG(
QUICKTEXT_ENABLE
COLOR(LIGHTBLUE)
"Basic Principles of Zoraban\n"
COLOR(DEFAULT)
"Fifth Principle - Other Blocks"
QUICKTEXT_DISABLE
BOX_BREAK

QUICKTEXT_ENABLE
COLOR(RED)
"Other blocks"
COLOR(DEFAULT)
" can also be used to\n"
COLOR(RED)
"stop the momentum"
COLOR(DEFAULT)
" of sliding blocks."
QUICKTEXT_DISABLE
BOX_BREAK

QUICKTEXT_ENABLE
"In Zoraban, placing blocks\n"
"to stop sliding blocks is\n"
"key to solving the puzzles."
QUICKTEXT_DISABLE
)
,
MSG(/* MISSING */)
,
MSG(/* MISSING */)
)

DEFINE_MESSAGE(0x7505, TEXTBOX_TYPE_BLUE, TEXTBOX_POS_VARIABLE,
MSG(/* MISSING */)
,
MSG(
QUICKTEXT_ENABLE
COLOR(LIGHTBLUE)
"Basic Principles of Zoraban\n"
COLOR(DEFAULT)
"Sixth Principle - Winning"
QUICKTEXT_DISABLE
BOX_BREAK

QUICKTEXT_ENABLE
"Congratulations!\n"
"You have mastered the\n"
"Basic Principles of Zoraban."
QUICKTEXT_DISABLE
BOX_BREAK

QUICKTEXT_ENABLE
"When you reach the final room,\n"
"you have "
COLOR(RED)
"won"
COLOR(DEFAULT)
" the game.\n"
QUICKTEXT_DISABLE
BOX_BREAK

QUICKTEXT_ENABLE
"Step onto the pedestal\n"
"to claim your prize and\n"
"return to the reception."
QUICKTEXT_DISABLE
)
,
MSG(/* MISSING */)
,
MSG(/* MISSING */)
)

DEFINE_MESSAGE(0x7506, TEXTBOX_TYPE_BLUE, TEXTBOX_POS_VARIABLE,
MSG(/* MISSING */),
MSG(
COLOR(LIGHTBLUE) "Ice Path" COLOR(DEFAULT) "\n" COLOR(LIGHTBLUE) "Pokémon Crystal" COLOR(DEFAULT) " (2000)"
BOX_BREAK
"This puzzle was originally designed\nfor the Game Boy. "
BOX_BREAK
"Some liberties have been taken\nwhen porting it to three dimensions."
BOX_BREAK
"The solutions remain mostly\nthe same."
BOX_BREAK
"Game Freak. (2001). \nPokémon " COLOR(LIGHTBLUE) "Crystal" COLOR(DEFAULT) " Version \n[Game Boy Color]. \n" COLOR(RED) "Nintendo." COLOR(DEFAULT)
),
MSG(/* MISSING */),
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
