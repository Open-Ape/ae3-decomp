#include "common.h"

void *func_0041B800(s32);
void FogHandlerEntity_construct(void *, s32);

void *FogHandlerEntity_create(s32 arg0) {
    void *p = func_0041B800(0x3B0);
    FogHandlerEntity_construct(p, arg0);
    return p;
}
