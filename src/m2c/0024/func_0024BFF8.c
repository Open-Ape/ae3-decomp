#include "common.h"
#include "m2c_macros.h"
_Bool func_001DA880();
_Bool func_001DB164();
_Bool func_001DB798();
void func_0024BFA8();
void func_0036EDE8();
s32 func_00435E80();
s32 func_0043DF08();
void func_0049A688();
extern s32 D_006493C0;
extern s8 D_0072C7A0;
extern s8 D_00771798;

s32 func_0024BFF8(void *arg0) {
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_a0_3;
    s32 temp_a1;
    s32 temp_a1_2;
    s32 temp_a2;
    s32 var_v0;
    s8 *var_s1;
    void *var_s0;

    var_v0 = 0;
    var_s0 = arg0;
    if (M2C_FIELD(arg0, s32 *, 8) != 0) {
        var_s1 = &D_0072C7A0;
        if (D_0072C7A0 == 0) {
            func_0049A688(&D_00771798);
            D_0072C7A0 = 1;
        }
        temp_a1 = M2C_FIELD(var_s0, s32 *, 0x10);
        var_s1 = &D_00771798;
        if (temp_a1 >= 0) {
            func_001DA880(var_s1, temp_a1, 1, 0);
            func_001DB798(var_s1, M2C_FIELD(var_s0, s32 *, 0x10));
        }
#ifdef VERSION_SCPS_15096
        /* The Japanese version forms this address here already, for the call of func_001DB164 below. */
        s32 *id = var_s0 + 0xC;
#endif
        temp_a1_2 = M2C_FIELD(var_s0, s32 *, 0xC);
        if (temp_a1_2 >= 0) {
            func_001DA880(var_s1, temp_a1_2, 1, 0);
            func_001DB798(var_s1, M2C_FIELD(var_s0, s32 *, 0xC));
        }
        func_0024BFA8(var_s0);
#ifdef VERSION_SCPS_15096
        /* One buffer to free here, at 0x18. The later versions first wait for the end of a transfer (0x18) and then free
           three buffers (0x24, 0x20 and 0x1C). */
        temp_a0 = M2C_FIELD(var_s0, s32 *, 0x18);
        if (temp_a0 != 0) {
            func_0036EDE8(temp_a0);
            M2C_FIELD(var_s0, s32 *, 0x18) = 0;
        }
#else
        if (M2C_FIELD(var_s0, s32 *, 0x18) >= 0) {
            do {
            } while (func_00435E80(M2C_FIELD(var_s0, s32 *, 0x18)) >= 0);
            M2C_FIELD(var_s0, s32 *, 0x18) = -1;
        }
        temp_a0 = M2C_FIELD(var_s0, s32 *, 0x24);
        if (temp_a0 != 0) {
            func_0043DF08(temp_a0);
            M2C_FIELD(var_s0, s32 *, 0x24) = 0;
        }
        temp_a0_2 = M2C_FIELD(var_s0, s32 *, 0x20);
        if (temp_a0_2 != 0) {
            func_0036EDE8(temp_a0_2);
            M2C_FIELD(var_s0, s32 *, 0x20) = 0;
        }
        temp_a0_3 = M2C_FIELD(var_s0, s32 *, 0x1C);
        if (temp_a0_3 != 0) {
            func_0036EDE8(temp_a0_3);
            M2C_FIELD(var_s0, s32 *, 0x1C) = 0;
        }
#endif
        temp_a2 = M2C_FIELD(var_s0, s32 *, 0x14);
        if (temp_a2 >= 0) {
#ifdef VERSION_SCPS_15096
            func_001DB164(var_s1, id, temp_a2);
#else
            func_001DB164(var_s1, var_s0 + 0xC, temp_a2);
#endif
            func_001DA880(var_s1, M2C_FIELD(var_s0, s32 *, 0xC), 1, 0);
            func_001DB798(var_s1, M2C_FIELD(var_s0, s32 *, 0xC));
            M2C_FIELD(var_s0, s32 *, 0x14) = -1;
        }
        M2C_FIELD(var_s0, void **, 8) = 0;
        var_v0 = 1;
        D_006493C0 -= 1;
    }
    return var_v0;
}
