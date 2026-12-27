#include "common.h"

void *operator_new(s32);
void MGSBikkuriManEntity_construct(void *, s32);

void *MGSBikkuriManEntity_create(s32 arg0) {
    void *p = operator_new(0xC80);
    MGSBikkuriManEntity_construct(p, arg0);
    return p;
}
