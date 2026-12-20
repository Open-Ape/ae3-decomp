#include "m2c_ee_packed.h"
#include "quadword_pair.h"

/* Inferred from the five handle slots and the matching timer index. */
struct Display_002B2964 {
    u8 pad[0x3C];
    f32 timers[5];
};

extern "C" {
extern s32 D_00692658[5];
extern u8 D_006354F6;
extern QuadwordPair D_006F72C0, D_006F72E0;
extern char D_006F7300[], D_006F7310[];
s32 sprintf(char *, const char *, ...);
s32 func_0037052C(s32);
s32 func_003704E8(s32);
s32 func_001E8BE8(const char *, const char *, QuadwordPair);
void func_001E48FC(void *, QuadwordPair);
void func_001E744C(void *, s32);
void func_001E7510(void *, m2c_ee_v4si);
void func_001E7708(void *, m2c_ee_v4si);
}

extern "C" void func_002B2964(Display_002B2964 *self, s32 number)
{
    char key[32];
    s32 slot = -1;
    for (s32 i = 0; i < 5; ++i) {
        if (!(u8)func_0037052C(D_00692658[i])) {
            slot = i;
            break;
        }
    }
    if (slot != -1) {
        sprintf(key, D_006F7300, number);
        if (!D_006354F6) {
            QuadwordPair desc;
            desc = D_006F72C0;
            D_00692658[slot] = func_001E8BE8(D_006F7310, key, desc);
            desc = D_006F72E0;
            func_001E48FC((void *)func_003704E8(D_00692658[slot]), desc);
            func_001E744C((void *)func_003704E8(D_00692658[slot]), 1);
            func_001E7510((void *)func_003704E8(D_00692658[slot]),
                          (m2c_ee_v4si)m2c_ee_vec4_bits(0.1f, slot * 0.08f + 0.516f, 0, 0));
            func_001E7708((void *)func_003704E8(D_00692658[slot]),
                          (m2c_ee_v4si)m2c_ee_vec4_bits(0.8f, 0.8f, 1, 1));
        }
        /* matching device: shift by the four-byte stride to add the base first. */
        ((Display_002B2964 *)((u8 *)self + ((u32)slot << 2)))->timers[0] = 180.0f;
    }
}
