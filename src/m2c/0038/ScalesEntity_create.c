#include "common.h"

void *operator_new(s32);
void ScalesEntity_construct(void *, s32);

void *ScalesEntity_create(s32 arg0) {
    void *p = operator_new(0x330);
    ScalesEntity_construct(p, arg0);
    return p;
}
