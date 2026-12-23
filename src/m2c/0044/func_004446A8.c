#include "common.h"
#include "m2c_macros.h"

void *func_00444658(u8 *self, u128 key);

void func_004454AC(s32);

/* The Japanese function is another one: it adjusts the object for func_004454AC, which is empty. */
#ifdef VERSION_SCPS_15096
void func_004446A8(s32 arg0) {
    func_004454AC(arg0 - 0x124);
}
#else
void *func_004446A8(u8 *self, u128 key) {
    return func_00444658(self - 0x10, key);
}
#endif
