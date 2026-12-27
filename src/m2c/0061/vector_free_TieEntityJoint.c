#include "common.h"
#include "m2c_macros.h"

M2C_UNK free();

/* Gives the memory of the list of joints back when a Tie object is taken down. */
void vector_free_TieEntityJoint(s32 arg0, s32 arg1) {
    if (arg1 != 0) {
        free(arg0);
    }
}
