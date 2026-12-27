#include "common.h"

extern void *operator_new(s32);
extern u8 MemoryManagerExdbAllocator_vtable[];
extern void **D_00692718;

/* Returns the allocator that settings tables use if none is given, the one of the memory manager; made at the first
 * call. */
void **exdb_getDefaultAllocator(void) {
    if (D_00692718 == 0) {
        void **p = operator_new(4);
        D_00692718 = p;
        *p = MemoryManagerExdbAllocator_vtable;
    }
    return D_00692718;
}
