#include "common.h"
#include "m2c_macros.h"

M2C_UNK operator_newArray(s32);

/* Gets memory for the rows of a settings table with plain new; used for some of the sound effect tables. */
void NewDeleteExdbAllocator_alloc(s32 arg0, s32 arg1) {
    operator_newArray(arg1);
}
