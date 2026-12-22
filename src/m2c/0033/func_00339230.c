#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00255284(s32, s32, M2C_UNK);           /* extern */
s32 func_0034A890();                                /* extern */
extern s32 D_00649678;
extern s32 D_006499AC;

void func_00339230(s32 arg0) {
    s32 temp_s0;

    if (func_003391EC() != 0) {
        return;
    }
    D_006499AC = arg0;
    temp_s0 = D_00649678;
    func_00255284(temp_s0, func_0034A890(), 0);
}
