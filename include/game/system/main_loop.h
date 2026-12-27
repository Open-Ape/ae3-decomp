#ifndef GAME_SYSTEM_MAIN_LOOP_H
#define GAME_SYSTEM_MAIN_LOOP_H

#include "common.h"

/* What the program is doing. */
enum MainState {
    MAIN_ENDED = 0,
    MAIN_STARTS = 1,        /* everything is being set up, at the start and after MAIN_RESTART */
    MAIN_RUNS = 2,          /* the loop runs, one round for each picture */
    MAIN_RESTART = 3,       /* asks main to set the game up again; nothing in the finished game sets it */
    MAIN_QUIT = 4           /* asks main to end; set by debug_updateDisplays when reboot_isRequested says so */
};

extern "C" {

extern s32 main_state;      /* enum MainState */

}

#endif
