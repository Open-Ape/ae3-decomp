#include "common.h"
#include "m2c_macros.h"

s32 tim2_getSize();
void *MemoryManager_allocate();
void tim2_writeHeader();
extern M2C_UNK D_007091F0;
extern M2C_UNK D_00709220;

/* Allocates an empty picture of the given size and registers it as a texture under the given name, if the object has
 * none yet. */
void Tim2_initialize(void **arg0, s32 arg1, s32 arg2, s8 *arg3) {
    void *temp_v0;

    if (*arg0 == NULL) {
        temp_v0 = MemoryManager_allocate(tim2_getSize(arg1, arg2), &D_00709220, &D_007091F0);
        *arg0 = temp_v0;
        tim2_writeHeader(temp_v0, arg1, arg2);
        Tim2_addToTexDb(arg0, arg3);
    }
}
