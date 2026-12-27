#include "common.h"

void *operator_new(s32);
void RAfterCamEntity_construct(void *, s32);

void *RAfterCamEntity_create(s32 arg0) {
    void *p = operator_new(0x160);
    RAfterCamEntity_construct(p, arg0);
    return p;
}
