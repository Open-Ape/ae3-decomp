#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_004C59CC(s32, s32, M2C_UNK);           /* extern */
M2C_UNK func_004C5AFC(s32, s32);                    /* extern */
M2C_UNK func_00541E9C(s32);                         /* extern */
M2C_UNK func_00541F74(s32);                         /* extern */
M2C_UNK func_005421FC(s32, s32);                    /* extern */
M2C_UNK func_0054225C(s32);                         /* extern */
M2C_UNK func_005422F4(s32);                         /* extern */
M2C_UNK func_00626C68(s32 *);                       /* extern */
M2C_UNK func_00626C70(M2C_UNK *);                   /* extern */
M2C_UNK func_00626D48(void *, M2C_UNK *);           /* extern */

void func_002BAEBC(void *arg0) {
    u8 sp[0x10];
    s32 *var_s3;
    s32 temp_a0;
    s32 temp_t7;
    s32 var_s1;
    s32 var_s2;
    void *var_s0;

    var_s0 = arg0;
    var_s1 = arg0 + 0x40;
    var_s2 = arg0 + 0x34;
    func_00541F74(var_s1);
    var_s3 = var_s0 + 0x18;
    func_005422F4(var_s1);
    func_00541E9C(var_s2);
    func_0054225C(var_s2);
    temp_t7 = M2C_FIELD(var_s0, s32 *, 0x28);
    func_005421FC(temp_t7, (s32) (M2C_FIELD(var_s0, s32 *, 0x30) - temp_t7) >> 2);
    func_00626D48(M2C_FIELD(var_s0, s32 *, 0x18) - 0xC, sp);
    func_00626C70(sp);
    func_00626C68(var_s3);
    func_004C59CC(M2C_FIELD(var_s0, s32 *, 0xC), M2C_FIELD(var_s0, s32 *, 0x10), 0);
    temp_a0 = M2C_FIELD(var_s0, s32 *, 0xC);
    func_004C5AFC(temp_a0, (s32) (M2C_FIELD(var_s0, s32 *, 0x14) - temp_a0) >> 2);
}
