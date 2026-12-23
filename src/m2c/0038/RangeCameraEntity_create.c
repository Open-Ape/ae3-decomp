#include "common.h"

void *func_0041B800(s32);
void RangeCameraEntity_construct(void *, s32);

void *RangeCameraEntity_create(s32 arg0) {
    void *p = func_0041B800(0x1100);
    RangeCameraEntity_construct(p, arg0);
    return p;
}
