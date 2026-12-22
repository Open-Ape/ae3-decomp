#include "common.h"
#include "m2c_macros.h"

M2C_UNK _ZN16RemoraObjectImpl10updateAnimEv();      /* extern */
void *func_0023CE90(void *);                        /* extern */
/* matching device: the definition takes the matrix by value; the ABI passes its address, so the call is the same. */
M2C_UNK func_00269800(s32, s32, s32);               /* extern */
s32 func_0026A854(void *);                          /* extern */
s32 func_0026AC6C(s32);                             /* extern */
M2C_UNK func_0026AE00(s32, s32, M2C_UNK);           /* extern */
M2C_UNK func_0026AE18(s32, s32);                    /* extern */
M2C_UNK func_0026B5B4(void *, void *, s32);         /* extern */
M2C_UNK func_003AEEA8(s32, s32);                    /* extern */
M2C_UNK func_003AEF08(s32, s32, s32);               /* extern */
M2C_UNK func_003B45E8(s32, s32, s32, void *, s32);       /* extern */

typedef union { s128 q[4]; u16 h[32]; } Q4_92DC;
s32 func_002692DC(void *arg0, s32 arg1, s32 arg2) {
    u8 sp[0x40];
    s32 temp_a0_2;
    s32 temp_s2;
    s32 temp_s4;
    s32 temp_t4;
    s32 var_s0;
    s32 var_t3;
    u16 *temp_t6;
    u16 *var_t5;
    u16 temp_t6_2;
    void *temp_a0;
    void *temp_s0;
    void *temp_t6_3;
    void *var_v0;

    temp_s4 = arg2 & 0xFF;
    if (M2C_FIELD(arg0, u8 *, 0x34) == 0) {
        _ZN16RemoraObjectImpl10updateAnimEv(arg0);
    }
    temp_s2 = M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s32 *, 4);
    temp_s0 = M2C_FIELD(M2C_FIELD(arg0, void **, 0x20), void **, 0xFC);
    func_003AEEA8(temp_s2, M2C_FIELD(arg0, s32 *, 0x2C));
    func_003AEF08(temp_s2, M2C_FIELD(arg0, s32 *, 0x30), M2C_FIELD(arg0, s32 *, 0x2C));
    var_v0 = func_0023CE90(temp_s0);
    temp_t6 = M2C_FIELD(arg0, u16 **, 0x3C);
    for (var_t3 = 0; var_t3 < *temp_t6; var_t3++) {
        temp_t6_2 = temp_t6[var_t3 + 1];
        if (temp_t6_2 != 0xFFFF) {
            temp_t6_3 = (void *)((temp_t6_2 << 6) + M2C_FIELD(arg0, s32 *, 0x30));
            *(Q4_92DC *)temp_t6_3 = *(Q4_92DC *)var_v0;
        }
        var_v0 = (u8 *)var_v0 + 0x40;
    }
    func_0026B5B4(sp, M2C_FIELD(arg0, void **, 0x20), temp_s4);
    if (M2C_FIELD(arg0, u8 *, 0x35) != 0) {
        temp_a0 = M2C_FIELD(arg0, void **, 0x20);
        var_s0 = 0;
        if (M2C_FIELD(temp_a0, s32 *, 0x110) != 0) {
            if (func_0026AC6C(func_0026A854(temp_a0)) != 0) {
                var_s0 = temp_s2;
                func_0026AE00(func_0026A854(M2C_FIELD(arg0, void **, 0x20)), temp_s2, 0);
            }
        }
        func_003B45E8(arg1, temp_s2, M2C_FIELD(arg0, s32 *, 0x30), sp, 0);
        if (var_s0 != 0) {
            func_0026AE18(func_0026A854(M2C_FIELD(arg0, void **, 0x20)), var_s0);
        }
    }
    temp_a0_2 = M2C_FIELD(arg0, s32 *, 0x28);
    if (temp_a0_2 != 0) {
        func_00269800(temp_a0_2, arg1, temp_s4);
    }
    return 1;
}
