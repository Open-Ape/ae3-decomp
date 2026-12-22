#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001BF09C();                 /* extern */
struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);   /* extern */
s128 *func_002BA170();                              /* extern */
M2C_UNK func_002BB03C();                    /* extern */
M2C_UNK func_002BB0A8();                         /* extern */
s32 func_002BB0D0();                                /* extern */
void func_0036D498(void *);                      /* extern */
s128 *func_0041B800();                       /* extern */
extern M2C_UNK D_006D6C68;

void func_001BF19C(s128 **arg0, s32 arg1, s32 arg2) {
    s128 **var_s2;
    s128 *node;
    s128 *var_s0;
    s128 *var_s1;
    s32 (***temp_a0)(M2C_UNK, s32, M2C_UNK *);
    s32 var_s3;

    *arg0 = NULL;
    var_s2 = arg0;
    var_s3 = arg1;
    if (var_s3 == 0) {
        goto block_3;
    }
    func_002BB03C(var_s3, arg2);
    node = func_0041B800(0x18);
    var_s1 = func_002BA170();
    func_0036D498((u8 *)node + 0x10);
    M2C_FIELD(node, s128 **, 0x14) = var_s1;
    M2C_FIELD(node, s128 ***, 0) = var_s2;
    *var_s2 = node;
    M2C_FIELD(node, s32 *, 8) = func_002BB0D0();
    var_s0 = *var_s2;
    temp_a0 = M2C_FIELD(var_s0, s32 (****)(M2C_UNK, s32, M2C_UNK *), 0x14);
    M2C_FIELD(var_s0, s32 *, 4) = (**temp_a0)(temp_a0, M2C_FIELD(var_s0, s32 *, 8) * 0xB0, &D_006D6C68);
    func_001BF09C(*var_s2, var_s3);
    func_001BF030((s32 *) *var_s2);
    func_002BB0A8(var_s3);
    return;
block_3:
    return;
}
