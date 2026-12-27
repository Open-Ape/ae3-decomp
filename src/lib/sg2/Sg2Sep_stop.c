#include "common.h"
#include "m2c_macros.h"

M2C_UNK Sg2Mod_queueByte();
s32 DIntr();
M2C_UNK EIntr();
s32 sh_collectClass();
void *sh_getPointer();
s32 sh_isValid();
extern M2C_UNK D_0072C4C0;

s32 Sg2Sep_stop(s32 arg0) {
    s32 temp_s1;
    void *temp_v0;

    temp_s1 = DIntr();
    sh_collectClass(&D_0072C4C0);
    temp_v0 = sh_getPointer(arg0);
    M2C_FIELD(temp_v0, s32 *, 0) = 2;
    M2C_FIELD(temp_v0, s32 *, 0xC) = -1;
    if (sh_isValid(M2C_FIELD(temp_v0, s32 *, 0x10)) != 0) {
        Sg2Mod_queueByte(M2C_FIELD(temp_v0, s32 *, 0x10), 0xFF);
        Sg2Mod_queueByte(M2C_FIELD(temp_v0, s32 *, 0x10), 0x40);
        Sg2Mod_queueByte(M2C_FIELD(temp_v0, s32 *, 0x10), 0xF7);
    }
    if (temp_s1 != 0) {
        EIntr();
    }
    return 0;
}
