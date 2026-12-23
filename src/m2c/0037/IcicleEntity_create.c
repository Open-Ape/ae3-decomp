#include "common.h"

void *func_0041B800(s32);
void IcicleEntity_construct(void *, s32);

void *IcicleEntity_create(s32 arg0) {
    void *p = func_0041B800(0x1D0);
    IcicleEntity_construct(p, arg0);
    return p;
}
