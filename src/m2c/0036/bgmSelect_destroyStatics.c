#include "common.h"
#include "m2c_macros.h"

M2C_UNK bgmSelect_initStatics(M2C_UNK, M2C_UNK);

/* Runs at the end of the program and destroys the maps of this file. */
void bgmSelect_destroyStatics(void) {
    bgmSelect_initStatics(0, 0xFFFF);
}
