#include "common.h"

f32 func_003318A0(void *, f32);
void func_0032A928(void *);
void func_0037C764(void *);
s32 func_0037C818(void *);
void func_0032A550(void *, s32, f32, s128, s128);

void func_0032C39C(u8 *self)
{
    s32 state = *(s32 *)(self + 0x3AC);

    if (state == 6) {
        if (func_003318A0(self + 0xB0, *(f32 *)(self + 0xB0)) >= 1.0f) {
            *(s32 *)(self + 0x3AC) = 7;
            func_0032A928(self);
            func_0037C764(self + 0x6A8);
            self[0x3C8] = 0;
        }
    } else if (state == 7) {
        *(s32 *)(self + 0x3B8) = 0;
        if (func_0037C818(self + 0x6A8)) {
            s128 v;

            self[0x3C8] = 1;
            v = *(s128 *)(self + 0x6C0);
            func_0032A550(self, 0, 3.0f, v, v);
        }
    }
}
