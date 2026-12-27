#include "common.h"
#include "m2c_macros.h"

s32 Puppet_findNode();
s32 Puppet_getLocalMatrices();
struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
M2C_UNK Octaword_fromText();

/* Binds the named propeller joint and saves its local matrix, leaving the controller unbound if the joint is missing. */
void enemy_Propel_initialize(void *arg0, void *arg1, s8 *arg2) {
    u8 sp[0x20];
    s32 temp_v0;
    s32 temp_v0_2;
    void *temp_t6;

    M2C_FIELD(arg0, void **, 0) = arg1;
    Octaword_fromText(sp, arg2);
    temp_v0 = Puppet_findNode(arg1, sp, 0);
    M2C_FIELD(arg0, s32 *, 4) = temp_v0;
    if (temp_v0 < 0) {
        M2C_FIELD(arg0, void **, 0) = NULL;
    } else {
        M2C_FIELD(arg0, s8 *, 8) = 0;
        M2C_FIELD(arg0, s8 *, 9) = 0;
        temp_v0_2 = Puppet_getLocalMatrices(arg1);
        M2C_FIELD(arg0, s32 *, 0x54) = 0;
        M2C_FIELD(arg0, s32 *, 0x50) = 0;
        temp_t6 = (M2C_FIELD(arg0, s32 *, 4) << 6) + temp_v0_2;
        M2C_FIELD(arg0, s128 *, 0x10) = (s128) M2C_FIELD(temp_t6, s128 *, 0);
        M2C_FIELD(arg0, s128 *, 0x20) = (s128) M2C_FIELD(temp_t6, s128 *, 0x10);
        M2C_FIELD(arg0, s128 *, 0x30) = (s128) M2C_FIELD(temp_t6, s128 *, 0x20);
        M2C_FIELD(arg0, s128 *, 0x40) = (s128) M2C_FIELD(temp_t6, s128 *, 0x30);
    }
}
