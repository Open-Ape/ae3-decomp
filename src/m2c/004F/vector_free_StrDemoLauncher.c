#include "common.h"
#include "m2c_macros.h"

M2C_UNK free();

/* Gives the memory of the launcher list back. */
void vector_free_StrDemoLauncher(s32 arg0, s32 arg1) {
    if (arg1 != 0) {
        free(arg0);
    }
}
