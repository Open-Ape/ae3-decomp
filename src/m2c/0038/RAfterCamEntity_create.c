#include "common.h"

void *func_0041B800(s32);
void RAfterCamEntity_construct(void *, s32);

void *RAfterCamEntity_create(s32 arg0) {
    void *p = func_0041B800(0x160);
    RAfterCamEntity_construct(p, arg0);
    return p;
}
