#ifndef GAME_TEXT_FNTPKT_TYPES_H
#define GAME_TEXT_FNTPKT_TYPES_H

/*
 * The texts on the screen, for C and C++: the types of src/game/text/fntpkt.cpp. Its functions are declared in fntpkt.h.
 *
 *   TextLabel     one text on the screen, a task of the tree of texts. text_create and its relatives make one and return its
 *                 handle; SHandle_h2p gives the address for a handle, SHandle_isAlive says whether the label still exists.
 *   TextPanel     the state of the label, which only the functions of the label know.
 *   TextStyle     how the letters look and where they stand. The file font_desc.exdb has a row for each style with a name.
 *   TextTint      a color that changes in the course of some seconds. All letters are multiplied by it.
 *   CSpr          one letter: a task below the label. "CSpr" is the name that the letters have in the tree.
 *   LetterStyle   what a letter is made from.
 *   LetterSprite  the picture of a letter in one frame.
 *   FrontFntPkt   the list of these pictures. The original name of the class.
 *   TextFile      a file with texts in memory, a task below "RichDocument/BinStaticData". Each text has a key.
 *   TextDocument  an older form of a text: a list of parts with their commands. Nothing makes one any more.
 *
 * Members without a known meaning are called by their offset in the NTSC-U and PAL versions. The Japanese version, which is
 * older, lacks what is taken out below, and its colors are 64 bits wide: many members have other offsets there. The offsets in
 * the comments are those of the later versions.
 */

#include "gs_color.h"
#include "game/text/command.h"

#ifdef __cplusplus
typedef bool TextFlag;
#else
typedef _Bool TextFlag;
#endif
/* matching device: the functions that set a flag store the low byte of their argument. An assignment would turn the
   argument into 0 or 1 first. */
#define SET_TEXT_FLAG(flag, value) (*(u8 *)&(flag) = (value))

/* What all tasks of the tree of texts begin with. The functions of the tree are in the original file rich_text. The virtual
 * functions, in their order: destructor, deleting destructor, onAdded, begin (in front of the first update), update, draw,
 * end (before it is deleted), onKill, then before and after update, before and after draw. In C++ this is the class CTask of
 * rich_text.h. */
#define TEXT_TASK_MEMBERS \
    void *table;                /* 0x00: the virtual functions */ \
    u8 hasBegun;                /* 0x04 */ \
    u8 isDead;                  /* 0x05: deleted at the end of the frame */ \
    u8 isPermanent;             /* 0x06 */ \
    u8 isPaused;                /* 0x07: neither updated nor drawn */ \
    void *info;                 /* 0x08: its name and the list of the tasks below it */ \
    s32 handle;                 /* 0x0C */ \
    s32 parent;                 /* 0x10: a handle */

/* A task without members of its own. */
typedef struct TextTask {
    TEXT_TASK_MEMBERS
} TextTask;

/* A name of up to 32 characters, copied and compared as two quadwords. Octaword_fromText makes it from a string. */
typedef union TextName {
    struct { s128 lo, hi; };
    char text[32];
} TextName;

/* Vectors of the C++ library. */
typedef struct HandleList { s32 *first, *last, *limit; } HandleList;
typedef struct CommandList { TextCommand **first, **last, **limit; } CommandList;
typedef struct LettersList { u16 **first, **last, **limit; } LettersList;
struct NextPageMark;            /* an animated picture (Layout_setFile) */

/* A color that changes to another one. The four parts are 1.0 for "as it is". The label has a pointer to a pointer to it. */
typedef struct TintState {
    s128 color;                 /* 0x00 */
    s128 target;                /* 0x10 */
    TextFlag isChanging;        /* 0x20 */
    f32 time;                   /* 0x24: seconds since the change began */
    u8 pad28[8];
    s128 start;                 /* 0x30: the color when the change began */
    f32 duration;               /* 0x40: seconds */
} TintState;                    /* 0x50 */

typedef struct TextTint {
    TintState *state;
} TextTint;

typedef struct TintList { TextTint **first, **last, **limit; } TintList;

/* TextStyle::source: where the text comes from */
enum {
    TEXT_FROM_DOCUMENT = 1,     /* a TextDocument */
    TEXT_FROM_UTF8 = 2,         /* a given text, without commands */
    TEXT_FROM_FILE = 3,         /* a TextFile */
    TEXT_FROM_WIDE = 4          /* a given text with 16 bits for a letter; not in the Japanese version */
};

typedef struct TextStyle {
    Color color;            /* 0x00 */
    Color savedColor;       /* 0x04: the color before the first command changed it */
    s32 colorChanged;       /* 0x08 */
    f32 x, y;               /* 0x0C: the place of the text in pixels */
    f32 width, height;      /* 0x14: of a letter */
    f32 spacing, leading;   /* 0x1C: between two letters, between two lines */
    f32 sizeX, sizeY;       /* 0x24: the scale of the letters */
    f32 dx, dy;             /* 0x2C: from the first letter to the next one */
    Color unknown_34;       /* 0x34: has the same default as the color */
    TextFlag blinks;        /* 0x38 */
    u16 unknown_3A;         /* 0x3A */
    f32 scaleX, scaleY;     /* 0x3C: a second scale, from the file */
    f32 readingY;           /* 0x44: moves the reading, which is written in small letters above a word */
    f32 readingSpacing;     /* 0x48 */
    f32 offsetX, offsetY;   /* 0x4C */
    s32 source;             /* 0x54: where the text comes from: TEXT_FROM_... */
    s32 file;               /* 0x58: for TEXT_FROM_FILE: the handle of the TextFile */
    TextName name;          /* 0x60: the name of the style in font_desc.exdb */
    s32 motion;             /* 0x80: a motion of the letters, from letterMotion_findKind */
    TextFlag centred;       /* 0x84: each line is moved to the left by half its width */
    f32 rate;               /* 0x88: letters in one step */
    TextName nextPagePlace; /* 0x90: where the mark for the next page stands: AS_RESOURCE, AS_SPECIFIED or CURSOR */
    f32 nextPageX, nextPageY; /* 0xB0 */
    f32 readingScale;       /* 0xB8 */
    s32 fadeStart, fadeStep; /* 0xBC: the opacity of a new letter, out of 255, and what it gains in each frame */
    f32 readingX;           /* 0xC4 */
#ifndef VERSION_SCPS_15096
    f32 gap;                /* 0xC8: added between two letters; not in the Japanese version */
#endif
} TextStyle;

/* TextPanel::state */
enum {
    TEXT_BEGINS_PART = 0,
    TEXT_SHOWS_PART = 1,
    TEXT_SHOWN = 2              /* all parts have been shown */
};

/* TextPanel::step, while a part is shown */
enum {
    TEXT_STEP_COMMAND = 0,      /* begin the next command */
    TEXT_STEP_LETTERS = 1,
    TEXT_STEP_READING = 2,
    TEXT_STEP_END = 3,          /* wait for a button at the end of the part */
    TEXT_STEP_WAIT = 4          /* wait for a button at a tag */
};

/* TextPanel::look and LetterStyle_setLook: ready-made looks. The names say the color. */
enum {
    TEXT_LOOK_NONE = -1,
    TEXT_LOOK_RED = 101,
    TEXT_LOOK_BLUE = 102,
    TEXT_LOOK_OWN = 103,        /* keeps the color of the text */
    TEXT_LOOK_WHITE = 104,
    TEXT_LOOK_PLAIN = 105       /* the picture of the letter without a color of its own */
};

/* TextPanel::drawMode */
enum {
    TEXT_DRAW_NORMAL = 300,
    TEXT_DRAW_MODE_1 = 301      /* the sprites of the letters have mode 1 */
};

typedef struct TextPanel {
    struct TextLabel *label; /* 0x00 */
    char *fileName, *key;   /* 0x04: two strings of the C++ library */
    s32 document;           /* 0x0C: for TEXT_FROM_DOCUMENT: the handle of the TextDocument */
    u32 part;               /* 0x10: the number of the part that is shown */
    s32 state;              /* 0x14: TEXT_BEGINS_PART and so on */
    s32 step;               /* 0x18: TEXT_STEP_... */
    s32 letter;             /* 0x1C: the number of the next letter */
    TextFlag stays;         /* 0x20: the text does not go on after its last letter */
    TextFlag instant;       /* 0x21: all letters come at once */
    TextFlag quiet;         /* 0x22: no sounds */
    TextFlag fadesIn;       /* 0x23: each letter is transparent at first */
    TextFlag yellow;        /* 0x24 */
    TextFlag colored;       /* 0x25: a command has set a color */
    s32 look;               /* 0x28: TEXT_LOOK_... */
    u8 unknown_2C[4];       /* 0x2C */
    s32 readingCount;       /* 0x30: how many words have a reading */
    s32 readingLetter;      /* 0x34: the number of letters in the reading so far */
    s128 wordStart, wordEnd; /* 0x40: the places of the first letter of a word and of the letter behind it */
    f32 wordMiddle;         /* 0x60 */
    HandleList reading;     /* 0x64: the letters of the reading */
    TextCommand **command;  /* 0x70: the next one */
    CommandList commands;   /* 0x74 */
    LettersList texts;      /* 0x80 */
    u16 **text;             /* 0x8C: the next one */
    LettersList readings;   /* 0x90 */
    u16 **nextReading;      /* 0x9C */
#ifndef VERSION_SCPS_15096
    HandleList letters;     /* 0xA0: all letters; not in the Japanese version */
#endif
    HandleList line;        /* 0xAC: the letters of this line */
    char *given;            /* 0xB8: a copy of the text that text_createUtf8 or text_createWide got */
    u16 *plain;             /* 0xBC: the same text with 16 bits for a letter */
    s32 entrance;           /* 0xC0: ENTRANCE_..., for the letters */
    s32 entry;              /* 0xC4: for TEXT_FROM_FILE: the text in the file, the commands of its first part, */
    s32 entryCommands;      /* 0xC8 */
    u32 partCount;          /* 0xCC: and the number of its parts */
    CommandList ownCommands; /* 0xD0: the commands that were made for this text */
    f32 opacity;            /* 0xDC */
#ifndef VERSION_SCPS_15096
    s32 tintFrame;          /* 0xE0: frames since a tint or the opacity was set; not in the Japanese version */
#endif
    TextFlag ended;         /* 0xE4 */
    s32 drawMode;           /* 0xE8: TEXT_DRAW_NORMAL or TEXT_DRAW_MODE_1 */
    TextStyle style;        /* 0xF0 */
    TintList tints, shades; /* 0x1C0 */
    struct NextPageMark *nextPage; /* 0x1D8: the picture that marks the end of a page */
    f32 nextPageTime;       /* 0x1DC */
    s128 box;               /* 0x1E0: the place and the size of the last letter */
    s128 cursorOffset;      /* 0x1F0: added to the cursor for the place of the mark */
    s128 cursor;            /* 0x200: the place of the last letter, in parts of the screen */
    TextName listener;      /* 0x210: told to all that listen before a tag */
    TextFlag showsNextPage; /* 0x230 */
    TextFlag canHurry;      /* 0x231: a button lets all letters come at once */
    TextFlag hurries;       /* 0x232 */
    s32 unknown_234;        /* 0x234 */
    TextFlag canSkip;       /* 0x238: a button ends the text */
    TextFlag followsVoice;  /* 0x239: the text goes on when the voice ends */
    s32 effect;             /* 0x23C: how the letters are drawn, for LetterEffects_get */
    s32 nextPageFrame;      /* 0x240: the frame in which the mark was moved last */
    s32 frame;              /* 0x244 */
    s32 column;             /* 0x248: letters in this line so far */
    TextFlag goesOn;        /* 0x24C: as if the button had been pressed */
    TextFlag ignoresButtons; /* 0x24D */
    HandleList page;        /* 0x250: the letters since the last wait */
    s128 place;             /* 0x260: in pixels; TextLabel_setPlace sets it */
    TextFlag moved;         /* 0x270 */
    s32 lastLetter;         /* 0x274: a handle */
    f32 placeSumX, placeSumY; /* 0x278 */
    TextFlag canMove;       /* 0x280: the place can change even between the second frame and the frame settleFrame */
    s32 settleFrame;        /* 0x284 */
    s32 letterDelay;        /* 0x288: frames until a new letter is seen */
    s32 stepsPerFrame;      /* 0x28C: for a text that comes at once */
#ifndef VERSION_SCPS_15096
    s32 placeFrame;         /* 0x290: frames since the place was set; from here on not in the Japanese version */
    void *widths;           /* 0x294: a map of the C++ library: the widths of single letters */
    s32 widthCount;         /* 0x298 */
    u8 pad29C[4];           /* 0x29C */
    TextFlag resetsColor;   /* 0x2A0: each piece of text is followed by a command for the plain color */
#endif
} TextPanel;

typedef struct TextLabel {
    TEXT_TASK_MEMBERS
    s32 framesAfterEnd;     /* 0x14 */
    TextPanel *panel;       /* 0x18 */
} TextLabel;                /* 0x1C */

typedef float TextVector __attribute__((vector_size(16)));

/* LetterStyle::entrance: from where a letter comes to its place. Nothing sets another one than 0. */
enum { ENTRANCE_NONE = 0, ENTRANCE_FROM_MIDDLE = 1, ENTRANCE_FROM_LEFT = 2, ENTRANCE_FROM_RIGHT = 3 };

typedef struct LetterSprite {
    s32 effect;             /* 0x00: how the letter is drawn, for LetterEffects_get; 2 at first */
    s32 code;               /* 0x04 */
    void *font;             /* 0x08 */
    s32 cell;               /* 0x0C: the number of the letter in its page of the font */
    f32 x, y;               /* 0x10 */
    f32 width, height;      /* 0x18 */
    f32 scaleX, scaleY;     /* 0x20 */
    s32 z;                  /* 0x28 */
    Color color;            /* 0x2C */
    u16 mode;               /* 0x30: 3: the letter is drawn as effect 3, with its own color */
    TextFlag centred;       /* 0x32: x is the middle of the letter */
} LetterSprite;

typedef struct LetterStyle {
    char font[0x20];        /* 0x00 */
    s32 column;             /* 0x20: the number of the letter in its line */
    f32 x, y;               /* 0x24 */
    f32 width, height;      /* 0x2C */
    f32 growX, growY;       /* 0x34: the size at first, as a part of the full size */
#ifndef VERSION_SCPS_15096
    f32 shift;              /* 0x3C: moves a narrow letter to the middle of its place; not in the Japanese version */
#endif
    Color color;            /* 0x40 */
    s32 fadeIn;             /* 0x44: 0 or 255 at first; gains the step in each frame, up to the limit */
    s32 fadeInLimit, fadeInStep; /* 0x48 */
    s16 mode;               /* 0x50: of the sprite, from 1 to 3; a letter with mode 0 is not drawn */
    TextFlag colored;       /* 0x52: set with a color of its own, unset with the plain one */
    f32 scaleX, scaleY;     /* 0x54 */
    Color red, green, blue, alpha, q; /* 0x5C: the parts of the color */
    TextFlag blinks;        /* 0x70 */
    TextFlag visible;       /* 0x71 */
    s32 entrance;           /* 0x74: ENTRANCE_... */
    s32 effect;             /* 0x78: of the sprite */
    s32 motion;             /* 0x7C */
    s32 fadeStart, fadeStep; /* 0x80: a second fading of the same kind, for the member "fade" of the letter */
    s32 delay;              /* 0x88: frames until the letter is seen */
} LetterStyle;

typedef struct CSpr {
    TEXT_TASK_MEMBERS
    s32 pulse;              /* 0x14: rises from 0 to 255 again and again if the letter blinks */
    u16 code;               /* 0x18 */
    LetterStyle style;      /* 0x1C */
    TextFlag leaves;        /* 0xA8: the letter fades out and is deleted */
    s32 rest;               /* 0xAC: 255 at first, falls to 0 then */
    f32 opacity;            /* 0xB0: the opacity of the panel */
    struct { TextVector *first, *last, *limit; } moves; /* 0xB4: the sum moves the letter */
    TextFlag centred;       /* 0xC0: the letter has its middle at its place */
    s128 tint, shade;       /* 0xD0: two factors for the color, from the lists of the panel */
    f32 unknown_F0;         /* 0xF0: 1 at first */
    TextFlag isReading;     /* 0xF4: only seen if readings are switched on (textSystem_showsReadings) */
    void **motion;          /* 0xF8 */
    TextFlag shown;         /* 0xFC */
    f32 offsetX, offsetY;   /* 0x100 */
    s32 alpha;              /* 0x108: the product of all factors */
    TextFlag begins;        /* 0x10C */
    s32 fade;               /* 0x110 */
    s128 box;               /* 0x120: place and size on the screen */
    s32 frame;              /* 0x130 */
#ifndef VERSION_SCPS_15096
    f32 advance;            /* 0x134: from this letter to the next one, 16 at first; not in the Japanese version */
#endif
} CSpr;

/* The name that the sources outside of this file have used so far. */
typedef CSpr TextLetter;

/* The pictures of all letters of a frame. There is one list (D_0063F92C), made when the text system starts. */
typedef struct FrontFntPkt {
    LetterSprite *sprites;      /* room for 1000 */
    u32 count;
#ifdef __cplusplus
    void OnInit();
#endif
} FrontFntPkt;

/* What a text file consists of. All positions count from the beginning of the file or of the area. */
typedef struct TextFileEntry {
    char key[0x20];
    u32 partCount;              /* 0x20 */
    u32 parts;                  /* 0x24: from the beginning of the parts */
} TextFileEntry;

typedef struct TextFilePart {
    u32 commandCount;
    s32 commands;               /* from the beginning of the commands */
} TextFilePart;

typedef struct TextFileCommand {
    s32 type;                   /* 1 to 5, as TextCommand::type */
    s32 value;                  /* type 1: the text, from the beginning of the strings; 4: a color */
} TextFileCommand;

/* The four pointers are empty in the file; TextFile_relocate fills them in. */
typedef struct TextFileHeader {
    s32 unknown_00;
    u32 entryCount;             /* 0x04 */
    s32 entriesOffset;          /* 0x08 */
    TextFileEntry *entries;     /* 0x0C */
    s32 partsOffset;            /* 0x10 */
    u8 *parts;                  /* 0x14 */
    s32 commandsOffset;         /* 0x18 */
    u8 *commands;               /* 0x1C */
    s32 stringsOffset;          /* 0x20 */
    char *strings;              /* 0x24 */
} TextFileHeader;

typedef struct TextFileData {
    void *file;                 /* 0x00 */
    s32 size;                   /* 0x04: not read */
    char *name;                 /* 0x08: a string of the C++ library */
    TextFileHeader *header;     /* 0x0C: the same as file */
    void *entries;              /* 0x10: a map of the C++ library from the key to the TextFileEntry */
    u32 entryCount;             /* 0x14 */
    u8 unknown_18[4];
    TextFlag isNamed;           /* 0x1C: the task has got its name */
} TextFileData;                 /* 0x20 */

typedef struct TextFile {
    TEXT_TASK_MEMBERS
    TextFileData *data;         /* 0x14 */
} TextFile;                     /* 0x18 */

/* The parts of a document, each a list of commands. */
typedef struct DocumentParts { CommandList **first, **last, **limit; } DocumentParts;

typedef struct TextDocument {
    TEXT_TASK_MEMBERS
    DocumentParts *parts;       /* 0x14 */
} TextDocument;

#endif
