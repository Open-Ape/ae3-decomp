/* matching device: limit the pending memory list to one for the timer and index stores. */
#include "common.h"
#include "m2c_macros.h"

void func_001043E8(void *, s32, u8);
void func_00104470(void *, s32);
extern s32 D_0072C754;

void func_004772DC(void *arg0) {
    s32 state;

    state = -1;
    if ((M2C_FIELD(arg0, u8 *, 0x78) == 0) && !(M2C_FIELD(arg0, f32 *, 0x6C) > 0.0f)) {
        state = M2C_FIELD(arg0, s32 *, 0x60);
    }
    switch (state) {
    case 2: return;
    case 0:
        D_0072C754 = 0;
        func_00104470(arg0, 1);
        /* fallthrough */
    case 1:
        if (D_0072C754 < 8) {
            func_001043E8(M2C_FIELD(((D_0072C754 * 4) + arg0), void **, 0x124), 2, 1);
            D_0072C754 += 1;
            {
                /* matching device: stage the value before its store. */
                f32 value = 1.0f;
                __asm__("" : "+f"(value));
                M2C_FIELD(arg0, f32 *, 0x6C) = value;
            }
            return;
        }
        func_001043E8(arg0, 7, 1);
        return;
    }
}
