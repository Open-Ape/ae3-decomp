#include "common.h"

void *operator_new(s32);
void HugeSpecterEntity_construct(void *, s32);

void *HugeSpecterEntity_create(s32 arg0) {
    void *p = operator_new(0x200);
    HugeSpecterEntity_construct(p, arg0);
    return p;
}
