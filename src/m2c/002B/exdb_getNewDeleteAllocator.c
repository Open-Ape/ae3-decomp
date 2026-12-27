#include "common.h"

extern void *operator_new(s32);
extern u8 MemoryManagerExdbAllocator_vtable[];
extern void **D_00692718;
extern void **D_0069271C;
extern u8 NewDeleteExdbAllocator_vtable[];



/* Returns the allocator for settings tables that works with plain new and delete; made at the first call, used for
 * some of the sound effect tables. */
void **exdb_getNewDeleteAllocator(void) {
    if (D_0069271C == 0) {
        void **p = operator_new(4);
        D_0069271C = p;
        *p = NewDeleteExdbAllocator_vtable;
    }
    return D_0069271C;
}
