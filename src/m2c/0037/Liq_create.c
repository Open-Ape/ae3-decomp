#include "common.h"

void *func_0041B800(s32);
void Liq_construct(void *, s32);

void *Liq_create(s32 arg0) {
    void *p = func_0041B800(0xB0);
    Liq_construct(p, arg0);
    return p;
}
