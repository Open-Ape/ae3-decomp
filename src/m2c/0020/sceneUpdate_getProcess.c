#include "common.h"

extern void *operator_new(s32);
extern u8 MemoryManagerExdbAllocator_vtable[];
extern void **D_00692718;
extern void **D_00647B74;
extern u8 SceneUpdateProcess_vtable[];



/* Gives the process that updates the scene of an area, made at the first call; it is added to the process list when a
 * stage area begins. */
void **sceneUpdate_getProcess(void) {
    if (D_00647B74 == 0) {
        void **p = operator_new(4);
        D_00647B74 = p;
        *p = SceneUpdateProcess_vtable;
    }
    return D_00647B74;
}
