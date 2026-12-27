#ifndef GAME_SYSTEM_LOADING_PICTURE_H
#define GAME_SYSTEM_LOADING_PICTURE_H

#include "common.h"

extern "C" {

/* A small picture (TIM2) inside of the program, packed. LoadScreen_update unpacks and shows it before game_loadData, when no picture
 * from the disc is in memory yet. */
extern char loadScreen_packedPicture[];

/* Its length as it is packed: 2187 bytes. */
s32 loadingPicture_getPackedSize();

}

#endif
