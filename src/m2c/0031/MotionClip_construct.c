#include "common.h"
#include "m2c_macros.h"

s32 (***Camera_getActiveRequest(s64))(M2C_UNK);
struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
M2C_UNK MotionClip_findMotion();

/* Describes what to play: the motion of the given name and which part of it at which speed. */
void MotionClip_construct(void *arg0, void *arg1, void *arg2) {
    M2C_FIELD(arg0, s32 *, 0x20) = (s32) M2C_FIELD(arg2, s32 *, 0);
    M2C_FIELD(arg0, s128 *, 0) = (s128) M2C_FIELD(arg1, s128 *, 0);
    M2C_FIELD(arg0, s32 *, 0x24) = (s32) M2C_FIELD(arg2, s32 *, 4);
    M2C_FIELD(arg0, s128 *, 0x10) = (s128) M2C_FIELD(arg1, s128 *, 0x10);
    M2C_FIELD(arg0, s32 *, 0x28) = (s32) M2C_FIELD(arg2, s32 *, 8);
    MotionClip_findMotion(arg0);
}
