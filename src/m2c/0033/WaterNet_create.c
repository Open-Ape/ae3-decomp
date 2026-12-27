#include "common.h"
#include "m2c_macros.h"

M2C_UNK gadget_getModelName();
s128 *operator_new();
M2C_UNK Matrix_construct();
void ModelHolder_construct_base();
extern s128 *D_00697220;
extern M2C_UNK WaterNet_vtable;
extern M2C_UNK D_0070F650;

/* Makes the gadget for swimming, number 11, together with the normal clothes, and remembers it as the only one. */
s128 *WaterNet_create(s32 arg0) {
    s128 *var_s0;
    s32 var_s1;
    s128 sp[2];

    var_s1 = arg0;
    var_s0 = operator_new(0xE0);
    gadget_getModelName(sp, &D_0070F650);
    ModelHolder_construct_base(var_s0, sp, sp, 1);
    M2C_FIELD(var_s0, s32 *, 0x6C) = var_s1;
    M2C_FIELD(var_s0, s32 *, 0x70) = 0xB;
    M2C_FIELD(var_s0, s8 *, 0x74) = 0;
    M2C_FIELD(var_s0, s8 *, 0x75) = 0;
    M2C_FIELD(var_s0, s8 *, 0x76) = 0;
    M2C_FIELD(var_s0, M2C_UNK **, 0) = &WaterNet_vtable;
    M2C_FIELD(var_s0, s32 *, 0x78) = 0;
    M2C_FIELD(var_s0, s32 *, 0x7C) = 0;
    M2C_FIELD(var_s0, s128 *, 0x90) = 0;
    M2C_FIELD(var_s0, s32 *, 0x80) = 0;
    M2C_FIELD(var_s0, s32 *, 0x84) = 0;
    Matrix_construct((u8 *)var_s0 + 0xA0);
    D_00697220 = var_s0;
    return var_s0;
}
