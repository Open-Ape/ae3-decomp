#include "common.h"
#include "m2c_macros.h"

s32 _sceSifLoadModuleBuffer(s32, s32, s32, void *);

s32 sceSifLoadModuleBuffer(s32 a0, s32 a1, s32 a2) {
    u8 sp[0x10];
    return _sceSifLoadModuleBuffer(a0, a1, a2, sp);
}
