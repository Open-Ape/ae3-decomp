#include "common.h"

void *operator_new(s32);
void HangerEntity_construct(void *, s32);

void *HangerEntity_create(s32 arg0) {
    void *p = operator_new(0x320);
    HangerEntity_construct(p, arg0);
    return p;
}
