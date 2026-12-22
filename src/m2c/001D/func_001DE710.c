#include "common.h"
#include "m2c_macros.h"

M2C_UNK **func_0041B800();                   /* extern */
M2C_UNK *func_0044E420();                    /* extern */
M2C_UNK func_004C5D14();         /* extern */

void func_001DE710(void *arg0) {
    struct { u8 prefix[32]; M2C_UNK **value; } local;
    M2C_UNK **var_s0;
    M2C_UNK *temp_v0;
    s32 var_s2;
    void *var_s1;

    M2C_FIELD(arg0, s32 *, 0x1410) = 0;
    var_s1 = arg0;
    var_s2 = 0x63;
    M2C_FIELD(arg0, s32 *, 0x1414) = 0;
    M2C_FIELD(arg0, s32 *, 0x1420) = 0;
    M2C_FIELD(arg0, s32 *, 0x1424) = 0;
    M2C_FIELD(arg0, s32 *, 0x1428) = 0;
    M2C_FIELD(arg0, s32 *, 0) = 0;
    M2C_FIELD(arg0, s32 *, 0x140C) = 0;
    M2C_FIELD(arg0, s32 *, 0x1408) = 0;
loop_1:
    var_s2 -= 1;
    var_s0 = func_0041B800(4);
    temp_v0 = func_0044E420(0xC);
    M2C_FIELD(temp_v0, M2C_UNK **, 4) = temp_v0;
    local.value = var_s0;
    *var_s0 = temp_v0;
    M2C_FIELD(temp_v0, M2C_UNK **, 0) = temp_v0;
    func_004C5D14(var_s1 + 0x1420, &local.value);
    if (var_s2 >= 0) {
        goto loop_1;
    }
    return;
}
