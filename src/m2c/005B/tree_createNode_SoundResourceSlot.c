#include "common.h"
#include "m2c_macros.h"

s32 malloc(M2C_UNK);
s32 malloc_alloc_oom_malloc(M2C_UNK);
M2C_UNK pair_copy_SoundResourceSlot(s32, s32);

/* Allocates a node of the map for a name with its set of sounds. */
s32 tree_createNode_SoundResourceSlot(s32 arg0, s32 arg1) {
    s32 temp_t7;
    s32 temp_v0;
    s32 var_s0;

    temp_v0 = malloc(0x18);
    var_s0 = temp_v0;
    if (temp_v0 == 0) {
        var_s0 = malloc_alloc_oom_malloc(0x18);
    }
    temp_t7 = var_s0 + 0x10;
    if (temp_t7 != 0) {
        pair_copy_SoundResourceSlot(temp_t7, arg1);
    }
    return var_s0;
}
