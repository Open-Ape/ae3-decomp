#include "common.h"
#include "m2c_macros.h"

void *malloc(M2C_UNK);
void *malloc_alloc_oom_malloc(M2C_UNK);
M2C_UNK pair_copy_ValueInterface(void *, s32);

/* Makes a node for the map of named values from a name and its value. */
void *tree_createNode_ValueInterface(s32 arg0, s32 arg1) {
    void *temp_t7;
    void *temp_v0;
    void *var_s0;

    temp_v0 = malloc(0x18);
    var_s0 = temp_v0;
    if (temp_v0 == NULL) {
        var_s0 = malloc_alloc_oom_malloc(0x18);
    }
    temp_t7 = var_s0 + 0x10;
    if (temp_t7 != NULL) {
        pair_copy_ValueInterface(temp_t7, arg1);
    }
    return var_s0;
}
