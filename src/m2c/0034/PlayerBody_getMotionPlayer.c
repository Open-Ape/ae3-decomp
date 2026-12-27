#include "common.h"
#include "m2c_macros.h"

void *MotionPlayer_clearQueue(void *);

void *PlayerBody_getMotionPlayer(void *arg0) {
    return MotionPlayer_clearQueue(M2C_FIELD(M2C_FIELD(M2C_FIELD(M2C_FIELD(arg0, void **, 0x2E4), void **, 4), void **, 4), void **, 8));
}
