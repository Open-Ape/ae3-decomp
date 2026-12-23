#include "common.h"
#include "m2c_macros.h"

void *func_0041B800(s32);
void TieEntity_construct(void *, s32);

void *TieEntity_create(s32 arg0) {
    void *p;

    p = func_0041B800(0x590);
    TieEntity_construct(p, arg0);
    return p;
}
