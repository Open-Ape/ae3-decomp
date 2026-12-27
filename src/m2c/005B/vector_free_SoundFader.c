#include "common.h"
#include "m2c_macros.h"

M2C_UNK free();

/* Frees the memory of the list of volume faders. */
void vector_free_SoundFader(s32 arg0, M2C_UNK ***arg1) {
    if (arg1 != NULL) {
        free(arg0);
    }
}
