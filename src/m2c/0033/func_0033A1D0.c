#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_002801EC();              /* extern */
s32 func_00281870();                                /* extern */
s32 func_0028197C();                  /* extern */
M2C_UNK func_0031B790();                  /* extern */
M2C_UNK func_0035AB88();             /* extern */
M2C_UNK func_0041A3B0();                  /* extern */
extern s8 D_0070FB20;

void func_0033A1D0(M2C_UNK **arg0) {
    u8 sp[0x20];
    M2C_UNK **temp_s0;
    s32 temp_s0_2;
    void **temp_t7;

    temp_t7 = M2C_FIELD(arg0, void ***, 8);
    if (temp_t7 != NULL) {
        M2C_FIELD(*temp_t7, void (**)(void **), 4)(temp_t7);
    }
    temp_s0 = M2C_FIELD(arg0, M2C_UNK ***, 4);
    if (temp_s0 != NULL) {
        func_0031B790(temp_s0);
        func_0041A3B0(temp_s0);
    }
    if (M2C_FIELD(arg0, M2C_UNK **, 0) != NULL) {
        temp_s0_2 = func_00281870();
        func_0035AB88(sp, &D_0070FB20);
        func_002801EC(func_0028197C(temp_s0_2, sp), M2C_FIELD(arg0, M2C_UNK **, 0));
    }
}
