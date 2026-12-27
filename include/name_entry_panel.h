#ifndef NAME_ENTRY_PANEL_H
#define NAME_ENTRY_PANEL_H

/* The panel on which a player enters a name, one for each side of the screen. TextEditor_construct_base constructs it,
   TextEditor_open loads its layouts and TextEditor_step runs it.

   The layout and the names are inferred from the accesses in those functions. Every offset behind a member that the
   Japanese version does not have is lower there. */

#include "common.h"

/* The number of characters the panel has room for. */
#ifdef VERSION_SCPS_15096
enum { NAME_SLOTS = 32 };
#else
enum { NAME_SLOTS = 48 };
#endif

/* The same type in C and C++. */
#ifdef __cplusplus
typedef bool PanelFlag;
#else
typedef _Bool PanelFlag;
#endif

typedef int PanelVector __attribute__((vector_size(16))); /* four floats */

/* The pictures of the panel. */
enum { BASE_LAYOUT, BAR_LAYOUT, DIGITS_LAYOUT, GAUGE_LAYOUT, MARK_LAYOUT, LAYOUTS };

struct Layout;
struct Icon;

typedef struct Grid { u8 pad[0x1C]; } Grid; /* the start of a menu object */
typedef struct Cell { s32 x, y; } Cell;
/* The key pressed last; -1 and -1 stand for none. The Japanese version compares the two numbers one by one. */
#ifdef VERSION_SCPS_15096
typedef union CellBits { Cell c; } CellBits;
#define IS_SET(cell) ((cell).c.x != -1 || (cell).c.y != -1)
#else
typedef union CellBits { Cell c; s64 both; } CellBits;
#define IS_SET(cell) ((cell).both != -1)
#endif

typedef struct Panel {
    u8 pad0[0x238];
    s32 side;
#ifndef VERSION_SCPS_15096
    /* These four members are not in the Japanese version. */
    s32 lineLength; /* characters in a line */
    f32 offset;
    u8 pad244[0xC];
    PanelVector letterSize;
    f32 pitch;
#endif
    s32 banks[2], loaded[2];
    s32 dirty[LAYOUTS];
    struct Layout *layouts[LAYOUTS];
    struct Layout *fade;
    f32 fadeTime, fadeEnd;
    s32 markPart;
    s32 modeParts[6], keyParts[12];
    s32 digitParts[9];
    s32 m318;
    PanelFlag blink;
    s32 leftParts[3], rightParts[3];
    f32 left, right;
    f32 m340, m344, m348, m34C;
    s32 result;
    f32 time, end;
    s32 mode, cursor;
#ifndef VERSION_SCPS_15096
    u8 pad364[0xC];
    PanelVector markPlace; /* not in the Japanese version */
#endif
    Grid keys;
    s32 tap;
    CellBits last;
    f32 hold, m3AC;
    char joined[NAME_SLOTS][8]; /* the whole text in one piece, from TextEditor_getText */
    char text[NAME_SLOTS][8];
    s32 label, sprite;
    PanelFlag active;
    Grid choice __attribute__((aligned(16))); /* it holds vectors */
    u8 pad6DC[0x74];
    /* The panel appears with TextEditor_fadeIn and disappears with TextEditor_fadeOut; TextEditor_stepFade moves it on. */
    f32 opacity;       /* from 0 to 1 */
    f32 opacityPeriod; /* the seconds this takes, negative while the panel disappears */
    PanelFlag opacityMoves;
    struct Icon *icon;
} Panel;

#endif
