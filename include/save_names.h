#ifndef SAVE_NAMES_H
#define SAVE_NAMES_H

/* Names on the memory card, for C and C++. The game and its minigame "mgs" keep their saves in two folders:

     GAME_FOLDER_NAME, GAME_SAVE_NAME            the game
     MGS_FOLDER_NAME, MGS_SAVE_NAME              the minigame
     MGS_TITLE_FOLDER_NAME, MGS_TITLE_SAVE_NAME  the same names for the title screen of the minigame

   A save name is a format for the number of the save. The later versions choose each name by the country of the disc,
   with a function; the title screen of the minigame has functions of its own. The Japanese version knows only its own
   names. */

#include "common.h"

#ifdef __cplusplus
extern "C" {
#endif

#ifdef VERSION_SCPS_15096

extern const char *const D_006923B0;
extern const char *const D_006923B4;
#define GAME_FOLDER_NAME D_006923B0
#define GAME_SAVE_NAME D_006923B4
#define MGS_FOLDER_NAME "BISCPS-15096-M00"
#define MGS_SAVE_NAME "BISCPS-15096-M0%d"
#define MGS_TITLE_FOLDER_NAME MGS_FOLDER_NAME
#define MGS_TITLE_SAVE_NAME MGS_SAVE_NAME

#else

const char *func_0029BC38(void);
const char *func_0029BC98(void);
const char *func_002CF278(void);
const char *func_002CF2B8(void);
const char *func_002C50C0(void);
const char *func_002C5100(void);
#define GAME_FOLDER_NAME func_0029BC38()
#define GAME_SAVE_NAME func_0029BC98()
#define MGS_FOLDER_NAME func_002CF278()
#define MGS_SAVE_NAME func_002CF2B8()
#define MGS_TITLE_FOLDER_NAME func_002C50C0()
#define MGS_TITLE_SAVE_NAME func_002C5100()

#endif

#ifdef __cplusplus
}
#endif

#endif
