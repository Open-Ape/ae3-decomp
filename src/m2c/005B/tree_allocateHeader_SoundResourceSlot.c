#include "common.h"
#include "m2c_macros.h"

s32 malloc(M2C_UNK);
s32 malloc_alloc_oom_malloc(M2C_UNK);

/* Allocates the header node of a map of sound sets. */
void tree_allocateHeader_SoundResourceSlot(s32 *arg0) {
    s32 var_v0;

    *arg0 = 0;
    var_v0 = malloc(0x18);
    if (var_v0 == 0) {
        var_v0 = malloc_alloc_oom_malloc(0x18);
    }
    *arg0 = var_v0;
}
