#include "common.h"
#include "m2c_macros.h"

M2C_UNK bgmSelect_initStatics(M2C_UNK, M2C_UNK);

/* Runs once before the game starts and makes the maps of this file. */
void bgmSelect_runInitStatics(void) {
    bgmSelect_initStatics(1, 0xFFFF);
}
