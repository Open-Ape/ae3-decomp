#include "common.h"

void *operator_new(s32);
void ForceEntity_construct(void *, s32);

void *ForceEntity_create(s32 arg0) {
    void *p = operator_new(0x120);
    ForceEntity_construct(p, arg0);
    return p;
}
