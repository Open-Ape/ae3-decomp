#include "common.h"

void *func_0041B800(s32);
void HangerEntity_construct(void *, s32);

void *HangerEntity_create(s32 arg0) {
    void *p = func_0041B800(0x320);
    HangerEntity_construct(p, arg0);
    return p;
}
