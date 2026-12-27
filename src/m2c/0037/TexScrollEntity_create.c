#include "common.h"

s128 *operator_new();
void TexScrollEntity_construct(void *, s32);

void *TexScrollEntity_create(s32 arg0) {
    void *p = operator_new(0xF0);
    TexScrollEntity_construct(p, arg0);
    return p;
}
