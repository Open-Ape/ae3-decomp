#include "common.h"

void *operator_new(s32);
void IcicleEntity_construct(void *, s32);

void *IcicleEntity_create(s32 arg0) {
    void *p = operator_new(0x1D0);
    IcicleEntity_construct(p, arg0);
    return p;
}
