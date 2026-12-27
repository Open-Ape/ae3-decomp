#include "common.h"
#include "m2c_macros.h"

M2C_UNK **operator_new();
void MGSGeneratorEntity_construct(void *, s32, s32, s32);

M2C_UNK **MGSGeneratorEntity_create(s32 arg0, s32 arg1, s32 arg2) {
    M2C_UNK **p;

    p = operator_new(0x1C0);
    MGSGeneratorEntity_construct(p, arg0, arg1, arg2);
    return p;
}
