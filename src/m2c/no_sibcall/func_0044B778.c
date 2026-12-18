/* matching device: -fno-optimize-sibling-calls keeps the retail instruction order. */
#include "common.h"
#include "m2c_macros.h"
#include "m2c_ee_packed.h"

void func_001043E8(void *, s32, u8);
void func_00104470(void *, s32);
void func_0010F1B0(void *, s32);
extern s32 D_00630220;
extern char D_006B83F8[];

void func_0044B778(void *arg0) {
    f32 duration;
    s32 state;
    void *first;

    state = -1;
    if ((M2C_FIELD(arg0, u8 *, 0x78) == 0) && !(M2C_FIELD(arg0, f32 *, 0x6C) > 0.0f)) {
        state = M2C_FIELD(arg0, s32 *, 0x60);
    }
    switch (state) {
    /* matching device: keep the upper bound in the state dispatch. */
    case 2: break;
    case 0:
        first = M2C_FIELD(arg0, void **, 0xE0);
        M2C_FIELD(first, f32 *, 0x114) = 1.0f;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x140), f32 *, 0x114) = 1.0f;
        func_0010F1B0(first, (s32)D_006B83F8);
        func_0010F1B0(M2C_FIELD(arg0, void **, 0x140), (s32)D_006B83F8);
        func_00104470(arg0, 1);
        switch (D_00630220) {
        case 0:
            duration = M2C_FIELD(arg0, f32 *, 0x464);
setTimer:
            M2C_FIELD(arg0, f32 *, 0x6C) = duration;
            break;
        case 2:
            duration = M2C_FIELD(arg0, f32 *, 0x46C);
            goto setTimer;
        case 1:
            duration = M2C_FIELD(arg0, f32 *, 0x468);
            goto setTimer;
        }
        break;
    case 1:
        {
            /* matching device: pack the zero lanes through general registers. */
            s32 zero = 0;
            s128 pair = m2c_ee_ppacw_bits(zero, zero);
            M2C_FIELD(arg0, s128 *, 0x130) = m2c_ee_ppacw_bits(pair, pair);
        }
        func_001043E8(arg0, 2, 1);
        break;
    }
}
