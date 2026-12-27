#include "common.h"

void *operator_new(s32);
void LightHandlerEntity_construct(void *, s32);

void *LightHandlerEntity_create(s32 arg0) {
    void *p = operator_new(0x3C0);
    LightHandlerEntity_construct(p, arg0);
    return p;
}
