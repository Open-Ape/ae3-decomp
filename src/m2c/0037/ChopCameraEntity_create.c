#include "common.h"

void *operator_new(s32);
void ChopCameraEntity_construct(void *, s32);

void *ChopCameraEntity_create(s32 arg0) {
    void *p = operator_new(0xF0);
    ChopCameraEntity_construct(p, arg0);
    return p;
}
