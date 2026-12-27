#include "common.h"
#include "m2c_macros.h"

M2C_UNK free();

/* Frees the memory of the list of loose points when a rope is destroyed. */
void vector_free_RopeEntityPoint(s32 arg0, s32 arg1) {
    if (arg1 != 0) {
        free(arg0);
    }
}
