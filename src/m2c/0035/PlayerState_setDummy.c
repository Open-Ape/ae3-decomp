#include "common.h"
#include "m2c_macros.h"

void *PlayerDummy_create();
void PlayerState_setInner(void *arg0, void *arg1);

void PlayerState_setDummy(void *arg0) {
    PlayerState_setInner(arg0, PlayerDummy_create());
    M2C_FIELD(arg0, s8 *, 0x2A) = 1;
}
