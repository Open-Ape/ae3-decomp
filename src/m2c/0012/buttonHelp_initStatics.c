#include "common.h"

extern s32 D_00631A70;

/* Clears the handle of the running help text before the game starts. */
void buttonHelp_initStatics(s32 arg0, s32 arg1) {
    if (((arg1 ^ 0xFFFF) | (arg0 ^ 1)) == 0) {
        D_00631A70 = 0;
    }
}
