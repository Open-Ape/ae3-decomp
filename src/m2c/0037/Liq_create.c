#include "common.h"

void *operator_new(s32);
void Liq_construct(void *, s32);

void *Liq_create(s32 arg0) {
    void *p = operator_new(0xB0);
    Liq_construct(p, arg0);
    return p;
}
