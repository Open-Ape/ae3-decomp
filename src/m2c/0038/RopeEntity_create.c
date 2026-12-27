#include "common.h"

void *operator_new(s32);
void RopeEntity_construct(void *, s32);

void *RopeEntity_create(s32 arg0) {
    void *p = operator_new(0x4E0);
    RopeEntity_construct(p, arg0);
    return p;
}
