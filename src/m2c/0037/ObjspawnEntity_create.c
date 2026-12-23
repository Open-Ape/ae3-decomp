#include "common.h"
#include "m2c_macros.h"

M2C_UNK *func_0041B800();
void ObjspawnEntity_construct(void *, s32);

void *ObjspawnEntity_create(s32 arg0) {
    void *p = func_0041B800(0x200);
    ObjspawnEntity_construct(p, arg0);
    return p;
}
