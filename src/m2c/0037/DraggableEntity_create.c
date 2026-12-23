#include "common.h"

void *func_0041B800(s32);
void DraggableEntity_construct(void *, s32);

void *DraggableEntity_create(s32 arg0) {
    void *p = func_0041B800(0x390);
    DraggableEntity_construct(p, arg0);
    return p;
}
