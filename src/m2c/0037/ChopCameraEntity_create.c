#include "common.h"

void *func_0041B800(s32);
void ChopCameraEntity_construct(void *, s32);

void *ChopCameraEntity_create(s32 arg0) {
    void *p = func_0041B800(0xF0);
    ChopCameraEntity_construct(p, arg0);
    return p;
}
