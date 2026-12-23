#include "common.h"

void *func_0041B800(s32);
void GuideEntity_construct(void *, s32);

void *GuideEntity_create(s32 arg0) {
    void *p = func_0041B800(0x120);
    GuideEntity_construct(p, arg0);
    return p;
}
