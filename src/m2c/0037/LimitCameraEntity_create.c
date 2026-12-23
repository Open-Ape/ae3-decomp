#include "common.h"

void *func_0041B800(s32);
void LimitCameraEntity_construct(void *, s32);

void *LimitCameraEntity_create(s32 arg0) {
    void *p = func_0041B800(0x1E0);
    LimitCameraEntity_construct(p, arg0);
    return p;
}
