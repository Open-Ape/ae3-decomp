#include "common.h"

s32 _sceSifLoadModuleBuffer();

/* matching device: an inlined call that keeps its result in a variable; the call stays a jal with its own epilogue, as in retail. */
static inline s32 loadModuleBuffer(void *ptr, s32 arg_len, void *args, void *modres) {
    s32 result = _sceSifLoadModuleBuffer(ptr, arg_len, args, modres);
    return result;
}

s32 sceSifLoadStartModuleBuffer(void *arg0, s32 arg1, void *arg2, void *arg3) {
    s32 result = loadModuleBuffer(arg0, arg1, arg2, arg3);
    return result;
}
