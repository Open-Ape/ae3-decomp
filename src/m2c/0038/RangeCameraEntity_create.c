#include "common.h"

void *operator_new(s32);
void RangeCameraEntity_construct(void *, s32);

void *RangeCameraEntity_create(s32 arg0) {
    void *p = operator_new(0x1100);
    RangeCameraEntity_construct(p, arg0);
    return p;
}
