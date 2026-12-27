#include "common.h"

void *operator_new(s32);
void RoundCameraEntity_construct(void *, s32);

void *RoundCameraEntity_create(s32 arg0) {
    void *p = operator_new(0x1C0);
    RoundCameraEntity_construct(p, arg0);
    return p;
}
