#include "common.h"
#include "m2c_macros.h"

/* Copies a place in a list of sound handles. */
void deque_copyIterator_SeHandle(void *arg0, void *arg1) {
    s32 b = M2C_FIELD(arg1, s32 *, 0);
    s32 c = M2C_FIELD(arg1, s32 *, 4);
    s32 d = M2C_FIELD(arg1, s32 *, 8);
    s32 a = M2C_FIELD(arg1, s32 *, 0xC);
    M2C_FIELD(arg0, s32 *, 0) = b;
    M2C_FIELD(arg0, s32 *, 4) = c;
    M2C_FIELD(arg0, s32 *, 8) = d;
    M2C_FIELD(arg0, s32 *, 0xC) = a;
    return;
}
