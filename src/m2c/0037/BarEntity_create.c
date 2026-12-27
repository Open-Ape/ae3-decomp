#include "common.h"

void *operator_new(s32);
void BarEntity_construct(void *, s32);

void *BarEntity_create(s32 arg0) {
    void *p = operator_new(0x4A0);
    BarEntity_construct(p, arg0);
    return p;
}
