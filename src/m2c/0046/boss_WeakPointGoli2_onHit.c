#include "common.h"
#include "m2c_macros.h"

void func_00104448(void *, s32);
f32 func_001044B8(void *, s32);
void func_0010CD14(void *);
void func_0020D244(s128, s128, f32, f32);
void func_00239630(void *);

s32 boss_WeakPointGoli2_onHit(void *self, s32 id, s32 unused, void *input)
{
    f32 total;
    /* matching device: reserve v0 for the result. */
    register s32 result asm("v0") = 0;

    /* matching device: test the status byte before saving the fourth argument. */
    register u8 valid asm("t7") = M2C_FIELD(self, u32 *, 0x4C) < 2U;
    asm("" : "+r"(input) : "r"(valid));
    /* matching device: save input in the first branch delay slot. */
    register void *other asm("s1") = input;
    if (valid && id != M2C_FIELD(self, s32 *, 0x12C)) {
        func_00239630(self + 0x134);
        func_0010CD14(self + 0x510);
        result = 0;
        if (!(M2C_FIELD(self, f32 *, 0x130) >= 50.0f)) {
            if (func_001044B8(self, 1) >= 0.5f) {
                func_0020D244(M2C_FIELD(self, s128 *, 0xF0), M2C_FIELD(other, s128 *, 0), 3.0f, 3.0f);
                func_0010CD14(self + 0x190);
                func_00104448(self, 1);
            }
            result = 1;
            total = M2C_FIELD(self, f32 *, 0x130) + M2C_FIELD(other, f32 *, 0x20);
            M2C_FIELD(self, f32 *, 0x130) = total;
            if (!(total < 50.0f)) {
                func_0010CD14(self + 0x270);
                func_0010CD14(self + 0x350);
                func_0010CD14(self + 0x590);
                result = 1;
                M2C_FIELD(M2C_FIELD(self, void **, 0xDC), _Bool *, 0x30) = 0;
            }
        }
    }
    return result;
}
