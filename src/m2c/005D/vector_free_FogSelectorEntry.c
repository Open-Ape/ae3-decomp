#include "common.h"
#include "m2c_macros.h"

M2C_UNK free();

/* Gives back the memory of the list of entries of a fog selector. */
void vector_free_FogSelectorEntry(s32 arg0, M2C_UNK ***arg1) {
    if (arg1 != NULL) {
        free(arg0);
    }
}
