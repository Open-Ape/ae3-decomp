#ifndef DATA_SELECT_H
#define DATA_SELECT_H

/* DataSelect: the six places for saved games in the menu of the memory card, for C and C++. DataSelect_open sets it up,
   DataSelect_update moves the choice, and DataSelect_updatePlayInfo shows what is in the chosen saved game.

   The name is from the game's own debug text "void <unnamed>::DataSelect::updatePlayInfo()" (DataSelect_updatePlayInfo). The names
   of the members are inferred: from what MemoryCardMenu_open hands to DataSelect_open, and from the parts of the pictures, such
   as "per%03d". */

#include "mc_access.h"
#include "text_message.h"

struct CardPanel;  /* an animated picture whose parts have names */
struct CardCursor;

typedef struct DataSelect {
    u8 active;
    McAccess *card;
    struct CardCursor *cursor;
    struct CardPanel *base;     /* the picture "ui_memcard_base" with the six places */
    struct CardPanel *main;     /* "ui_memcard_main": what is in a saved game */
    struct CardPanel *survival; /* "ui_memcard_survival": the same for one from the survival mode */
    u8 pad18[8];
    TextMessage label;          /* the last stage, or that there is no saved game */
    s32 index;                  /* number of the chosen saved game; -1: none yet */
    s32 percent;                /* how much of the game is done there */
#ifndef VERSION_SCPS_15096
    TextFlag isSurvival;        /* not in the Japanese version */
#endif

#ifdef __cplusplus
    void updatePlayInfo() __asm__("DataSelect_updatePlayInfo");
#endif
} DataSelect;

#endif
