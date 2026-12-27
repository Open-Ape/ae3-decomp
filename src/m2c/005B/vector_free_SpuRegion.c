#include "common.h"
#include "m2c_macros.h"

M2C_UNK free();

/* Frees the memory of the list of used regions at the end of the program. */
void vector_free_SpuRegion(s32 arg0, s32 arg1) {
    if (arg1 != 0) {
        free(arg0);
    }
}
