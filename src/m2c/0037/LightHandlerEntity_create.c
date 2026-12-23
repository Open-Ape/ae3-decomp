#include "common.h"

void *func_0041B800(s32);
void LightHandlerEntity_construct(void *, s32);

void *LightHandlerEntity_create(s32 arg0) {
    void *p = func_0041B800(0x3C0);
    LightHandlerEntity_construct(p, arg0);
    return p;
}
