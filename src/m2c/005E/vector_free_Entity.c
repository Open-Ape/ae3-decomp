#include "common.h"
#include "m2c_macros.h"

M2C_UNK free();

/* Library code: frees the pointer array of a vector of objects, for example the list of dash balls or of monkey cars. */
void vector_free_Entity(s32 arg0, s32 arg1) {
    if (arg1 != 0) {
        free(arg0);
    }
}
