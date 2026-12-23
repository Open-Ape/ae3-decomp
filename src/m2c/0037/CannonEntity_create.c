#include "common.h"

void *func_0041B800(s32);
void CannonEntity_construct(void *, s32);

void *CannonEntity_create(s32 arg0) {
    void *p = func_0041B800(0xA00);
    CannonEntity_construct(p, arg0);
    return p;
}
