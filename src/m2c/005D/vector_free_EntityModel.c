#include "common.h"
#include "m2c_macros.h"

M2C_UNK free();

/* Gives back the memory of the list of models of a stage object. */
void vector_free_EntityModel(s32 arg0, s32 arg1) {
    if (arg1 != 0) {
        free(arg0);
    }
}
