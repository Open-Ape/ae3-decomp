#include "common.h"
#include "m2c_macros.h"

s32 func_0044517C(u8 *self, void *source, s32, void *hit);
extern void (*D_006A3568)(void);

void *func_00445428(s32);

/* The Japanese function is another one: it adjusts the object for func_00445428. */
#ifdef VERSION_SCPS_15096
void *func_00445410(s32 arg0) {
    return func_00445428(arg0 - 0x124);
}
#else
s32 func_00445410(u8 *self, void *source, s32 arg2, void *hit) {
    return func_0044517C(self - 0x10, source, arg2, hit);
}
#endif
