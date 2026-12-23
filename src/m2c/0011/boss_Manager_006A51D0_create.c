#include "common.h"
#include "m2c_macros.h"

M2C_UNK **func_0041B800(M2C_UNK);
M2C_UNK boss_TomoukiTestRobo_construct(M2C_UNK **);
extern M2C_UNK boss_Manager_006A51D0_vtable;

M2C_UNK **boss_Manager_006A51D0_create(s32 arg0) {
    M2C_UNK **temp_v0;
    M2C_UNK **temp_v0_2;

    temp_v0 = func_0041B800(0x60);
    boss_Manager_construct_base(temp_v0, arg0);
    M2C_FIELD(temp_v0, M2C_UNK **, 0) = (M2C_UNK *) &boss_Manager_006A51D0_vtable;
    temp_v0_2 = func_0041B800(0x22B0);
    boss_TomoukiTestRobo_construct(temp_v0_2);
    M2C_FIELD(temp_v0, M2C_UNK ***, 0x5C) = temp_v0_2;
    return temp_v0;
}
