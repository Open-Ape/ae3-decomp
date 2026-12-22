#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001F0268();                         /* extern */
M2C_UNK func_00240674();                            /* extern */
s32 func_00281870();                                /* extern */
M2C_UNK func_002819B0();              /* extern */
M2C_UNK func_0035AB88();        /* extern */
M2C_UNK func_0035E474();                         /* extern */
s32 func_003704E8();                             /* extern */
s32 func_0037052C();                        /* extern */
M2C_UNK func_0041A3B0();                   /* extern */
M2C_UNK func_0052A4E0();                   /* extern */
extern M2C_UNK D_006AFEF0;
extern M2C_UNK D_006F0DC8;

void func_00298938(M2C_UNK *arg0) {
    u8 sp[0x20];
    s32 temp_a0;
    s32 temp_s0;
    void **temp_t7;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006AFEF0;
    if (func_0037052C(M2C_FIELD(arg0, s32 *, 0x130)) & 0xFF) {
        func_001F0268(func_003704E8(M2C_FIELD(arg0, s32 *, 0x130)));
    }
    temp_t7 = M2C_FIELD(arg0, void ***, 0x164);
    if (temp_t7 != NULL) {
        M2C_FIELD(*temp_t7, void (**)(void **), 4)(temp_t7);
    }
    func_00240674();
    temp_a0 = M2C_FIELD(arg0, s32 *, 0x16C);
    if (temp_a0 >= 0) {
        func_0035E474(temp_a0);
        M2C_FIELD(arg0, s32 *, 0x16C) = -1;
    }
    temp_s0 = func_00281870();
    func_0035AB88(sp, &D_006F0DC8);
    func_002819B0(temp_s0, sp);
    func_0052A4E0(arg0);
    func_0041A3B0(arg0);
}
