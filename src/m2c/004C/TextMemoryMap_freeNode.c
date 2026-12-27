#include "common.h"
#include "m2c_macros.h"

M2C_UNK free();

/* Frees storage for the allocation tracker's tree nodes or header when the supplied node count is nonzero. */
void TextMemoryMap_freeNode(s32 arg0, void *arg1) {
    if (arg1 != NULL) {
        free(arg0);
    }
}
