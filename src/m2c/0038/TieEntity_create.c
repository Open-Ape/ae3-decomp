#include "common.h"
#include "m2c_macros.h"

void *operator_new(s32);
void TieEntity_construct(void *, s32);

void *TieEntity_create(s32 arg0) {
    void *p;

    p = operator_new(0x590);
    TieEntity_construct(p, arg0);
    return p;
}
