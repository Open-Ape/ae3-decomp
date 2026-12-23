#include "common.h"

void *func_0041B800(s32);
void BarrelEntity_construct(void *, s32);

void *BarrelEntity_create(s32 arg0) {
    void *p = func_0041B800(0x2D0);
    BarrelEntity_construct(p, arg0);
    return p;
}
