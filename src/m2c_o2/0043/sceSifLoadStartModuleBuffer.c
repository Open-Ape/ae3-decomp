#include "common.h"

u8 _sceSifLoadModuleBuffer();

s32 sceSifLoadStartModuleBuffer(void *arg0, s32 arg1, void *arg2, void *arg3) {
    return _sceSifLoadModuleBuffer(arg0, arg1, arg2, arg3);
}
