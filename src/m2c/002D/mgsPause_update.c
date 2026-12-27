#include "common.h"
#include "m2c_macros.h"

M2C_UNK MGSPause_update(M2C_UNK **);
extern M2C_UNK **D_00693D24;

/* Runs the pause menu of Mesal Gear Solid once per frame. */
void mgsPause_update(void) {
    MGSPause_update(D_00693D24);
}
