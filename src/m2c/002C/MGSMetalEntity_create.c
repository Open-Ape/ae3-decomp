#include "common.h"

void *operator_new(s32);
void MGSMetalEntity_construct(void *, s32);

void *MGSMetalEntity_create(s32 arg0) {
    void *p = operator_new(0x360);
    MGSMetalEntity_construct(p, arg0);
    return p;
}
