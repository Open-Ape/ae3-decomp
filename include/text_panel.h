#ifndef TEXT_PANEL_H
#define TEXT_PANEL_H

/* The texts on the screen, for C and C++:

     TextLabel   the object of a text; func_003704E8 gives its address for a handle
     TextPanel   the state of the text, which only the functions of the label know. func_004CAF28 builds it.
     TextStyle   how the letters look and where they stand. func_001E3A54 sets the defaults, func_001E3CE4 reads the
                 style of a given name from the file font_desc.exdb.

   The names are inferred from the functions that read and write the members. Members without a known meaning are called
   by their offset in the NTSC-U and PAL versions.

   The Japanese version, which is older, lacks what is taken out below, and its three colors are 64 bits wide. So the
   members between the list "letters" and the third color have other offsets there. */

#include "gs_color.h"
#include "text_command.h"

#ifdef __cplusplus
typedef bool TextFlag;
#else
typedef _Bool TextFlag;
#endif
/* matching device: the functions that set a flag store the low byte of their argument. An assignment would turn the
   argument into 0 or 1 first. */
#define SET_TEXT_FLAG(flag, value) (*(u8 *)&(flag) = (value))

/* A name of up to 32 characters, copied and compared as two quadwords. Octaword_fromText makes it from a string. */
typedef union TextName {
    struct { s128 lo, hi; };
    char text[32];
} TextName;

/* Vectors of the C++ library. */
typedef struct HandleList { s32 *first, *last, *limit; } HandleList;
typedef struct CommandList { TextCommand **first, **last, **limit; } CommandList;
typedef struct LettersList { u16 **first, **last, **limit; } LettersList;
struct TextTint;     /* a color that changes in the course of time */
struct NextPageMark; /* an animated picture */
typedef struct TintList { struct TextTint **first, **last, **limit; } TintList;

typedef struct TextStyle {
    Color color;
    Color savedColor;       /* the color before the first command changed it */
    s32 colorChanged;
    f32 x, y;               /* the place of the text in pixels */
    f32 width, height;      /* of a letter */
    f32 spacing, leading;   /* between two letters, between two lines */
    f32 sizeX, sizeY;       /* the scale that func_001E7708 sets */
    f32 dx, dy;             /* from the first letter to the next one */
    Color field124;         /* has the same default as the color */
    TextFlag blinks;
    u16 field12A;
    f32 scaleX, scaleY;     /* a second scale, from the file */
    f32 readingY;           /* moves the reading, which is written in small letters above a word */
    f32 readingSpacing;
    f32 offsetX, offsetY;
    s32 source;             /* the kind of the text. 1: a document, 2: UTF-8, 3: a text file, 4: 16 bits for a letter */
    s32 file;               /* for source 3, a handle */
    TextName name;          /* the name of the style in font_desc.exdb */
    s32 motion;             /* a motion of the letters, from func_001ECE88 */
    TextFlag centred;       /* each line is moved to the left by half its width */
    f32 rate;               /* letters in one step */
    TextName nextPagePlace; /* where the mark for the next page stands: AS_RESOURCE, AS_SPECIFIED or CURSOR */
    f32 nextPageX, nextPageY;
    f32 readingScale;
    s32 fadeStart, fadeStep; /* the opacity of a new letter, out of 255, and what it gains in each frame */
    f32 readingX;
#ifndef VERSION_SCPS_15096
    f32 gap;                /* added between two letters; not in the Japanese version */
#endif
} TextStyle;

typedef struct TextPanel {
    struct TextLabel *label;
    char *fileName, *key;   /* two strings of the C++ library */
    s32 document;           /* for source 1, a handle */
    u32 part;               /* the number of the part that is shown */
    s32 state;              /* 0: begin a part, 1: show it, 2: all parts have been shown */
    s32 step;               /* 0: the next command, 1: letters, 2: a reading, 3: the end of a part, 4: wait at a tag */
    s32 letter;             /* the number of the next letter */
    TextFlag stays;         /* the text does not go on after its last letter */
    TextFlag instant;       /* all letters come at once */
    TextFlag quiet;         /* no sounds */
    TextFlag fadesIn;       /* each letter is transparent at first */
    TextFlag yellow;
    TextFlag colored;       /* a command has set a color */
    s32 look;               /* one of the ready-made looks 101 to 105, or -1 */
    u8 pad02C[4];
    s32 readingCount;       /* how many words have a reading */
    s32 readingLetter;      /* the number of letters in the reading so far */
    s128 wordStart, wordEnd; /* the places of the first letter of a word and of the letter behind it */
    f32 wordMiddle;
    HandleList reading;     /* the letters of the reading */
    TextCommand **command;  /* the next one */
    CommandList commands;
    LettersList texts;
    u16 **text;             /* the next one */
    LettersList readings;
    u16 **nextReading;
#ifndef VERSION_SCPS_15096
    HandleList letters;     /* all letters; not in the Japanese version */
#endif
    HandleList line;        /* the letters of this line */
    char *given;            /* for the sources 2 and 4: a copy of the text that func_001E8D68 or func_001E8EB4 got */
    u16 *plain;             /* the same text with 16 bits for a letter */
    s32 entrance;           /* how the letters come in */
    s32 entry;              /* for source 3: the text in the file, the commands of its first part, */
    s32 entryCommands;
    u32 partCount;          /* and the number of its parts */
    CommandList ownCommands; /* the commands that were made for this text */
    f32 opacity;
#ifndef VERSION_SCPS_15096
    s32 tintFrame;          /* frames since a tint or the opacity was set; not in the Japanese version */
#endif
    TextFlag ended;
    s32 field0E8;           /* 300 at first; 301 gives letters of mode 1 */
    TextStyle style;
    TintList tints, shades;
    struct NextPageMark *nextPage; /* the picture that marks the end of a page */
    f32 nextPageTime;
    s128 box;               /* the place and the size of the last letter */
    s128 cursorOffset;      /* added to the cursor for the place of the mark */
    s128 cursor;            /* the place of the last letter, in parts of the screen */
    TextName listener;      /* told to all that listen before a tag */
    TextFlag showsNextPage;
    TextFlag canHurry;      /* a button lets all letters come at once */
    TextFlag hurries;
    s32 field234;
    TextFlag canSkip;       /* a button ends the text */
    TextFlag followsVoice;  /* the text goes on when the voice ends */
    s32 effect;             /* how the letters are drawn, for func_001ED15C */
    s32 nextPageFrame;      /* the frame in which the mark was moved last */
    s32 frame;
    s32 column;             /* letters in this line so far */
    TextFlag goesOn;        /* as if the button had been pressed */
    TextFlag ignoresButtons;
    HandleList page;        /* the letters since the last wait */
    s128 place;             /* in pixels; func_001E7614 sets it */
    TextFlag moved;
    s32 lastLetter;         /* a handle */
    f32 placeSumX, placeSumY;
    TextFlag canMove;       /* the place can change even between the second frame and the frame settleFrame */
    s32 settleFrame;
    s32 letterDelay;        /* frames until a new letter is seen */
    s32 stepsPerFrame;      /* for a text that comes at once */
#ifndef VERSION_SCPS_15096
    s32 placeFrame;         /* frames since the place was set; from here on not in the Japanese version */
    void *widths;           /* a map of the C++ library: the widths of single letters */
    s32 widthCount;
    u8 pad29C[4];
    TextFlag resetsColor;   /* each piece of text is followed by a command for the plain color */
#endif
} TextPanel;

typedef struct TextLabel {
    void *table;            /* the virtual functions */
    s32 handle;
    void *children;         /* the letters */
    u8 pad0C[8];
    s32 framesAfterEnd;
    TextPanel *panel;
} TextLabel;

#endif
