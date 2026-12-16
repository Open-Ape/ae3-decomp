#include "common.h"
#include "m2c_macros.h"

void func_005D14EC();
extern M2C_UNK D_006B4BC8;
extern M2C_UNK D_006B4BE0;

void func_005D2844(void *arg0, s32 *arg1) {
    s32 temp_t7;
    u32 var_t4;
    void *temp_t6;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B4BC8;
    func_005D14EC(arg0 + 0x10);
    M2C_FIELD(arg0, void **, 0x40) = NULL;
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B4BE0;
    var_t4 = 0;
    M2C_FIELD(arg0, s32 *, 0x44) = (s32) *arg1;
    do {
        temp_t7 = var_t4 * 4;
        temp_t6 = (u8 *)arg1 + temp_t7;
        var_t4 += 1;
        M2C_FIELD((arg0 + temp_t7), s32 *, 0x48) = (s32) M2C_FIELD(temp_t6, s32 *, 4);
    } while (var_t4 < 0x20U);
}
