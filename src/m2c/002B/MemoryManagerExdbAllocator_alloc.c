#include "common.h"
#include "m2c_macros.h"

M2C_UNK MemoryManager_allocate(s32, s32, M2C_UNK *);
extern M2C_UNK D_006F8DC0;

/* Gives memory from the memory manager of the game to the reader of exdb tables; the text names the purpose. */
void MemoryManagerExdbAllocator_alloc(s32 arg0, s32 arg1, s32 arg2) {
    MemoryManager_allocate(arg1, arg2, &D_006F8DC0);
}
