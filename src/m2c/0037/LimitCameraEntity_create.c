#include "common.h"

void *operator_new(s32);
void LimitCameraEntity_construct(void *, s32);

void *LimitCameraEntity_create(s32 arg0) {
    void *p = operator_new(0x1E0);
    LimitCameraEntity_construct(p, arg0);
    return p;
}
