#include "common.h"
#include "m2c_macros.h"

M2C_UNK free();

/* Gives back the memory of a list of pointers to segments. */
void vector_free_ForceSegment(s32 arg0, s32 arg1) {
    if (arg1 != 0) {
        free(arg0);
    }
}
