#include "common.h"
#include "m2c_macros.h"

M2C_UNK ipicStreams_updateAll();
extern u8 D_00635548;

/* Moves all films of single pictures on in every frame, unless a menu of the developers has halted the game. */
void IpicStreamTask_update(void) {
    if (D_00635548 == 0) {
        ipicStreams_updateAll();
    }
}
