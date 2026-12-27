#include "common.h"
#include "m2c_macros.h"

M2C_UNK *operator_new();
void ObjspawnEntity_construct(void *, s32);

void *ObjspawnEntity_create(s32 arg0) {
    void *p = operator_new(0x200);
    ObjspawnEntity_construct(p, arg0);
    return p;
}
