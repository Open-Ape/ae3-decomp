#include "common.h"

void *func_0041B800(s32);
void EnvSeHolderEntity_construct(void *, s32);

void *EnvSeHolderEntity_create(s32 arg0) {
    void *p = func_0041B800(0x90);
    EnvSeHolderEntity_construct(p, arg0);
    return p;
}
