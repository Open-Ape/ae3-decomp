#include "common.h"
#include "m2c_macros.h"

M2C_UNK Exdbboss_attack_damage_destruct();
extern M2C_UNK ExdbTable_boss_attack_damage_vtable;
extern M2C_UNK ExdbTable_vtable;

/* Gives the rows with the settings for the damage of boss attacks back to their allocator and frees their name index,
 * but not the object. */
void ExdbTable_boss_attack_damage_destruct(M2C_UNK **arg0) {
    M2C_UNK **var_s0;

    var_s0 = arg0;
    *var_s0 = &ExdbTable_boss_attack_damage_vtable;
    Exdbboss_attack_damage_destruct((u8 *)arg0 + 0xC);
    *var_s0 = &ExdbTable_vtable;
    return;
}
