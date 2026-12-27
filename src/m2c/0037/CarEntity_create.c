#include "common.h"

void *operator_new(s32);
void CarEntity_construct(void *, s32);

void *CarEntity_create(s32 arg0) {
    void *p = operator_new(0x430);
    CarEntity_construct(p, arg0);
    return p;
}
