#include "common.h"
#include "m2c_macros.h"

s32 (***func_0015DCDC(s32, s32))(M2C_UNK);
M2C_UNK Octaword_fromText();
extern M2C_UNK D_006A5CD8;
extern M2C_UNK D_006A5D98;
extern M2C_UNK D_006A5EC8;
extern M2C_UNK D_006A5EF0;
extern M2C_UNK D_006CD608;

void func_0049D2A8(void *arg0) {
    s32 var_s2;
    void *var_s0;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006A5D98;
    var_s0 = arg0 + 0x40;
    var_s2 = 2;
    Octaword_fromText(arg0 + 0x10, &D_006CD608);
    M2C_FIELD(arg0, s8 *, 0x30) = 0;
    M2C_FIELD(arg0, s32 *, 0x34) = 0;
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006A5EC8;
    do {
        M2C_FIELD(var_s0, M2C_UNK **, 0) = &D_006A5D98;
        var_s2 -= 1;
        Octaword_fromText(var_s0 + 0x10, &D_006CD608);
        M2C_FIELD(var_s0, s8 *, 0x30) = 0;
        M2C_FIELD(var_s0, s32 *, 0x34) = 0;
        M2C_FIELD(var_s0, M2C_UNK **, 0) = &D_006A5CD8;
        var_s0 += 0x40;
    } while (var_s2 != -1);
    M2C_FIELD(arg0, M2C_UNK **, 0x100) = &D_006A5D98;
    Octaword_fromText(arg0 + 0x110, &D_006CD608);
    M2C_FIELD(arg0, s8 *, 0x130) = 0;
    M2C_FIELD(arg0, s32 *, 0x134) = 0;
    M2C_FIELD(arg0, M2C_UNK **, 0x100) = &D_006A5EF0;
}
