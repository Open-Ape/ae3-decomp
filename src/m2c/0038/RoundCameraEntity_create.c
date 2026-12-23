#include "common.h"

void *func_0041B800(s32);
void RoundCameraEntity_construct(void *, s32);

void *RoundCameraEntity_create(s32 arg0) {
    void *p = func_0041B800(0x1C0);
    RoundCameraEntity_construct(p, arg0);
    return p;
}
