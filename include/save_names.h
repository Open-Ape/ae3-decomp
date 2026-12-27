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

const char *saveNames_getFolder(void);
const char *saveNames_getFileFormat(void);
const char *mgsSaveScreen_getFolderName(void);
const char *mgsSaveScreen_getSaveNameFormat(void);
const char *mgsMemoryCheck_getFolderName(void);
const char *mgsMemoryCheck_getSaveNameFormat(void);
#define GAME_FOLDER_NAME saveNames_getFolder()
#define GAME_SAVE_NAME saveNames_getFileFormat()
#define MGS_FOLDER_NAME mgsSaveScreen_getFolderName()
#define MGS_SAVE_NAME mgsSaveScreen_getSaveNameFormat()
#define MGS_TITLE_FOLDER_NAME mgsMemoryCheck_getFolderName()
#define MGS_TITLE_SAVE_NAME mgsMemoryCheck_getSaveNameFormat()

#endif

#ifdef __cplusplus
}
#endif

#endif
