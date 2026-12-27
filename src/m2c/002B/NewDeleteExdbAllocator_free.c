#include "common.h"
#include "m2c_macros.h"

M2C_UNK operator_deleteArray(s32);

/* Gives the rows of a settings table back with plain delete; called when a table that was loaded with this allocator
 * is dropped. */
void NewDeleteExdbAllocator_free(s32 arg0, s32 arg1) {
    if (arg1 != 0) {
        operator_deleteArray(arg1);
    }
}
