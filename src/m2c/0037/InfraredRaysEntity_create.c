#include "common.h"

void *func_0041B800(s32);
void InfraredRaysEntity_construct(void *, s32);

void *InfraredRaysEntity_create(s32 arg0) {
    void *p = func_0041B800(0x1B0);
    InfraredRaysEntity_construct(p, arg0);
    return p;
}
