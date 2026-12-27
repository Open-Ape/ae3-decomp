#include "common.h"

void *operator_new(s32);
void EnvSeHolderEntity_construct(void *, s32);

void *EnvSeHolderEntity_create(s32 arg0) {
    void *p = operator_new(0x90);
    EnvSeHolderEntity_construct(p, arg0);
    return p;
}
