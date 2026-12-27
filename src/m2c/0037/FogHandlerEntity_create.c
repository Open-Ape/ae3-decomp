#include "common.h"

void *operator_new(s32);
void FogHandlerEntity_construct(void *, s32);

void *FogHandlerEntity_create(s32 arg0) {
    void *p = operator_new(0x3B0);
    FogHandlerEntity_construct(p, arg0);
    return p;
}
