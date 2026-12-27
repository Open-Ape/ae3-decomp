#include "common.h"
#include "m2c_macros.h"

M2C_UNK free();

/* Library code: frees the pointer array of the remembered settings of breakable objects. */
void vector_free_BreakableSettings(s32 arg0, s32 arg1) {
    if (arg1 != 0) {
        free(arg0);
    }
}
