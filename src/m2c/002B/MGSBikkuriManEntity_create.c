#include "common.h"

void *func_0041B800(s32);
void MGSBikkuriManEntity_construct(void *, s32);

void *MGSBikkuriManEntity_create(s32 arg0) {
    void *p = func_0041B800(0xC80);
    MGSBikkuriManEntity_construct(p, arg0);
    return p;
}
