#include "common.h"

extern u8 D_0072DBE0;
extern f32 D_00649918;
void *_Znwj(u32);
void func_00109B34(void *, void *, u8, f32);

s32 func_0010A16C(void *a, u8 b, f32 c) {
    if (D_0072DBE0 == 0 || D_00649918 <= 20.0f) {
        func_00109B34(_Znwj(0x70), a, b, c);
        D_0072DBE0 = 1;
        return 1;
    }
    return 0;
}
