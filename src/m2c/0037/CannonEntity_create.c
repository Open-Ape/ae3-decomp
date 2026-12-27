#include "common.h"

void *operator_new(s32);
void CannonEntity_construct(void *, s32);

void *CannonEntity_create(s32 arg0) {
    void *p = operator_new(0xA00);
    CannonEntity_construct(p, arg0);
    return p;
}
