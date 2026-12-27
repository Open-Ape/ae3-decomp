#include "common.h"

void *operator_new(s32);
void BarrelEntity_construct(void *, s32);

void *BarrelEntity_create(s32 arg0) {
    void *p = operator_new(0x2D0);
    BarrelEntity_construct(p, arg0);
    return p;
}
