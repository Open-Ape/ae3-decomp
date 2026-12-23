#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00104470();
M2C_UNK func_0046A50C();
M2C_UNK func_0046A604();
M2C_UNK func_0046A704();
M2C_UNK func_0046A820();
M2C_UNK func_0046A8A8();
M2C_UNK func_0046C890();

void boss_GimmickManager_doUpdate(void *arg0) {
    s32 temp_t7;
    s32 var_t6;

    temp_t7 = M2C_FIELD(arg0, s32 *, 0x58);
    switch (temp_t7) {
    case 1:
        func_0046A50C(arg0);
        return;
    case 2:
        func_0046A604(arg0);
        return;
    case 3:
        func_0046A704(arg0);
        return;
    case 4:
        func_0046A820(arg0);
        return;
    case 5:
        func_0046A8A8(arg0);
        return;
    case 6:
        var_t6 = -1;
        if ((M2C_FIELD(arg0, u8 *, 0x78) == 0) && !(M2C_FIELD(arg0, f32 *, 0x6C) > 0.0f)) {
            var_t6 = M2C_FIELD(arg0, s32 *, 0x60);
        }
        if (var_t6 == 0) {
            func_0046C890(M2C_FIELD(arg0, s32 *, 0x138));
            func_00104470(arg0, 1);
            return;
        }
    default:
        return;
    }
}
