#include "common.h"
#include "m2c_macros.h"

M2C_UNK *playerFile_getPart();
s32 strcmp(M2C_UNK *, s32);
extern M2C_UNK D_00713248;

s32 playerFile_hasPart(s32 arg0, s32 arg1, s32 arg2) {
    M2C_UNK *var_v0;

    var_v0 = playerFile_getPart(arg0, arg1);
    if (var_v0 == NULL) {
        var_v0 = &D_00713248;
    }
    return strcmp(var_v0, arg2) == 0;
}
