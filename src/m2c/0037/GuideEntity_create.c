#include "common.h"

void *operator_new(s32);
void GuideEntity_construct(void *, s32);

void *GuideEntity_create(s32 arg0) {
    void *p = operator_new(0x120);
    GuideEntity_construct(p, arg0);
    return p;
}
