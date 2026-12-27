#include "common.h"
#include "m2c_macros.h"

M2C_UNK Sg2Mod_queueByte();
M2C_UNK sh_assertValid();
s32 DIntr();
M2C_UNK EIntr();
void *sh_getPointer();
s32 sh_isValid();

s32 Sg2Sep_stopAtOnce(s32 arg0) {
    s32 temp_s1;
    void *temp_v0;

    temp_s1 = DIntr();
    if (sh_isValid(arg0) != 0) {
        temp_v0 = sh_getPointer(arg0);
        if (M2C_FIELD(temp_v0, s32 *, 0) > 0) {
            M2C_FIELD(temp_v0, s32 *, 0) = 2;
            M2C_FIELD(temp_v0, s32 *, 0xC) = -1;
            if (sh_isValid(M2C_FIELD(temp_v0, s32 *, 0x10)) != 0) {
                sh_assertValid(M2C_FIELD(temp_v0, s32 *, 0x10));
                Sg2Mod_queueByte(M2C_FIELD(temp_v0, s32 *, 0x10), 0xFF);
                Sg2Mod_queueByte(M2C_FIELD(temp_v0, s32 *, 0x10), 0x41);
                Sg2Mod_queueByte(M2C_FIELD(temp_v0, s32 *, 0x10), 0xF7);
            }
        }
    }
    if (temp_s1 != 0) {
        EIntr();
    }
    return 0;
}
