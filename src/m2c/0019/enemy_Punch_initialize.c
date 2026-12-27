#include "common.h"
#include "m2c_macros.h"

s32 Puppet_findNode();
M2C_UNK Octaword_fromText();

/* Binds the punch to a named puppet node and makes it visible on success, clearing the puppet reference if lookup fails. */
void enemy_Punch_initialize(void *arg0, s32 arg1, s32 arg2) {
    u8 sp[0x20];
    s32 temp_v0;

    M2C_FIELD(arg0, s32 *, 0) = arg1;
    Octaword_fromText(sp, arg2);
    temp_v0 = Puppet_findNode(arg1, sp, 0);
    M2C_FIELD(arg0, s32 *, 4) = temp_v0;
    if (temp_v0 < 0) {
        M2C_FIELD(arg0, s32 *, 0) = 0;
    } else {
        M2C_FIELD(arg0, s8 *, 8) = 1;
    }
}
