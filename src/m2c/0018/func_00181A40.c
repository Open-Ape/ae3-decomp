#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);         /* extern */
s32 func_0036F508();         /* extern */
extern M2C_UNK D_00698E48;

void func_00181A40(void *arg0) {
    s32 temp_t5;
    s32 temp_v0;
    s32 var_s1;
    void *var_s0;

    var_s1 = 0x10;
    temp_t5 = M2C_FIELD(M2C_FIELD(arg0, void **, 0), s32 *, 0x7C);
    if (temp_t5 < 0x10) {
        var_s1 = temp_t5;
    }
    var_s0 = arg0;
    if (M2C_FIELD(arg0, s32 *, 0xC) >= var_s1) {
        goto block_5;
    }
    if (func_0036F508(&D_00698E48, 0, 0x64) >= M2C_FIELD(M2C_FIELD(var_s0, void **, 0), s32 *, 0x84)) {
        goto block_5;
    }
    temp_v0 = func_0018165C(var_s0 + 0x1C, var_s1 - M2C_FIELD(var_s0, s32 *, 0xC)) + 1;
    M2C_FIELD(var_s0, s32 *, 0x10) = temp_v0;
    if (temp_v0 == 0) {
        goto block_5;
    }
    func_0018194C(var_s0, 1);
    return;
block_5:
    return;
}
