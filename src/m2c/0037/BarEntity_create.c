#include "common.h"

void *func_0041B800(s32);
void BarEntity_construct(void *, s32);

void *BarEntity_create(s32 arg0) {
    void *p = func_0041B800(0x4A0);
    BarEntity_construct(p, arg0);
    return p;
}
