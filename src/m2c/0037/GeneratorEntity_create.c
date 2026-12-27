#include "common.h"
#include "m2c_macros.h"

s32 getAreaValues();
s32 Variables_getNumber();
void *operator_new(s32);
void GeneratorEntity_construct(void *, void *);

void *GeneratorEntity_create(void *arg0) {
    void *p;
    if (M2C_FIELD(arg0, u8 *, 0x60) != 0) {
        M2C_FIELD(arg0, s8 *, 0x61) = Variables_getNumber(getAreaValues(), arg0);
    }
    p = operator_new(0x200);
    GeneratorEntity_construct(p, arg0);
    return p;
}
