#include "common.h"
#include "m2c_macros.h"

void *operator_new(s32);
void Stone_construct(void *, s32);

void *Stone_create(s32 arg0) {
    void *p;

    p = operator_new(0x3A0);
    Stone_construct(p, arg0);
    return p;
}
