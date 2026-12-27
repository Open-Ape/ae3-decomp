#include "common.h"
#include "m2c_macros.h"

s32 Puppet_findNode();
s32 Puppet_getLocalMatrices();
M2C_UNK Octaword_fromText();

/* Binds the scope to a named node, saving its local pose and starting at minus 90 degrees if found, or clearing the
 * puppet reference otherwise. */
void enemy_Scope_initialize(void *arg0, s32 arg1, s32 arg2) {
    u8 sp[0x20];
    s32 temp_v0;
    s32 temp_v0_2;
    void *temp_t6;

    M2C_FIELD(arg0, s32 *, 0) = arg1;
    Octaword_fromText(sp, arg2);
    temp_v0 = Puppet_findNode(arg1, sp, 0);
    M2C_FIELD(arg0, s32 *, 4) = temp_v0;
    if (temp_v0 < 0) {
        M2C_FIELD(arg0, s32 *, 0) = 0;
    } else {
        M2C_FIELD(arg0, s8 *, 8) = 1;
        temp_v0_2 = Puppet_getLocalMatrices(arg1);
        M2C_FIELD(arg0, s32 *, 0x54) = 0;
        temp_t6 = (void *) ((M2C_FIELD(arg0, s32 *, 4) << 6) + temp_v0_2);
        M2C_FIELD(arg0, f32 *, 0x50) = -1.5707964f;
        M2C_FIELD(arg0, s128 *, 0x10) = (s128) M2C_FIELD(temp_t6, s128 *, 0);
        M2C_FIELD(arg0, s128 *, 0x20) = (s128) M2C_FIELD(temp_t6, s128 *, 0x10);
        M2C_FIELD(arg0, s128 *, 0x30) = (s128) M2C_FIELD(temp_t6, s128 *, 0x20);
        M2C_FIELD(arg0, s128 *, 0x40) = (s128) M2C_FIELD(temp_t6, s128 *, 0x30);
    }
}
