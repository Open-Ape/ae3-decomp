#include "common.h"
#include "m2c_macros.h"

M2C_UNK MemoryManager_free(s32);

/* Gives the rows of a settings table back to the memory manager; called when a table that was loaded with the default
 * allocator is dropped. */
void MemoryManagerExdbAllocator_free(s32 arg0, s32 arg1) {
    MemoryManager_free(arg1);
}
