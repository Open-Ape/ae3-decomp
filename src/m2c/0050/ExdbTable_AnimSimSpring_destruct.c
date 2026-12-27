#include "common.h"
#include "m2c_macros.h"

M2C_UNK ExdbAnimSimSpring_destruct();
extern M2C_UNK ExdbTable_AnimSimSpring_vtable;
extern M2C_UNK ExdbTable_vtable;

/* Gives the rows with the settings for simulated springs and wings on models back to their allocator and frees their
 * name index, but not the object. */
void ExdbTable_AnimSimSpring_destruct(M2C_UNK **arg0) {
    M2C_UNK **var_s0;

    var_s0 = arg0;
    *var_s0 = &ExdbTable_AnimSimSpring_vtable;
    ExdbAnimSimSpring_destruct((u8 *)arg0 + 0xC);
    *var_s0 = &ExdbTable_vtable;
    return;
}
