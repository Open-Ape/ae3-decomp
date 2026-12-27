#include "common.h"

void *operator_new(s32);
void DraggableEntity_construct(void *, s32);

void *DraggableEntity_create(s32 arg0) {
    void *p = operator_new(0x390);
    DraggableEntity_construct(p, arg0);
    return p;
}
