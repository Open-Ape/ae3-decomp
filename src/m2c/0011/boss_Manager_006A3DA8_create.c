#include "common.h"
#include "m2c_macros.h"

void func_00108990(void *, f32);
M2C_UNK func_0010DB3C();
M2C_UNK boss_Manager_construct_base();
M2C_UNK *func_0041B800(s32);
M2C_UNK boss_GoliacHead_construct();
M2C_UNK boss_Goliac_construct();
extern M2C_UNK D_00630468;
extern M2C_UNK *boss_Manager_006A3DA8_vtable;
extern M2C_UNK *D_006BA8E8;

M2C_UNK *boss_Manager_006A3DA8_create(M2C_UNK *arg0) {
    M2C_UNK *temp_v0;
    M2C_UNK *temp_v0_2;
    M2C_UNK *var_s0;
    M2C_UNK *var_s1;

    var_s0 = arg0;
    temp_v0 = func_0041B800(0x60);
    var_s1 = temp_v0;
    boss_Manager_construct_base(temp_v0, var_s0);
    M2C_FIELD(var_s1, M2C_UNK **, 0) = &boss_Manager_006A3DA8_vtable;
    boss_GoliacHead_construct(func_0041B800(0x1180));
    temp_v0_2 = func_0041B800(0x1F0);
    var_s0 = temp_v0_2;
    boss_Goliac_construct(temp_v0_2);
    M2C_FIELD(var_s1, M2C_UNK **, 0x5C) = var_s0;
    func_0011069C();
    func_00108990(&D_006BA8E8, 0);
    func_0010DB3C(&D_00630468, 0x11);
    return var_s1;
}
