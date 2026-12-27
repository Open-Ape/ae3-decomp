#include "common.h"

void *operator_new(s32);
void InfraredRaysEntity_construct(void *, s32);

void *InfraredRaysEntity_create(s32 arg0) {
    void *p = operator_new(0x1B0);
    InfraredRaysEntity_construct(p, arg0);
    return p;
}
