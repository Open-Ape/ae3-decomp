#include "common.h"
#include "m2c_macros.h"

void *PlayerBody_getModelMatrix();

/* Gives the matrix of the player's model as the place of the target, when the player is the one that gets caught. */
void CatchTarget_Player_getMatrix(void *arg0, void *arg1) {
    void *temp_v0;

    temp_v0 = PlayerBody_getModelMatrix(M2C_FIELD(arg0, s32 *, 0x6C));
    M2C_FIELD(arg1, s128 *, 0) = (s128) M2C_FIELD(temp_v0, s128 *, 0);
    M2C_FIELD(arg1, s128 *, 0x10) = (s128) M2C_FIELD(temp_v0, s128 *, 0x10);
    M2C_FIELD(arg1, s128 *, 0x20) = (s128) M2C_FIELD(temp_v0, s128 *, 0x20);
    M2C_FIELD(arg1, s128 *, 0x30) = (s128) M2C_FIELD(temp_v0, s128 *, 0x30);
}
