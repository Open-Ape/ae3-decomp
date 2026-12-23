#include "common.h"
#include "m2c_macros.h"

M2C_UNK *func_0041B800();
void SaruCar2Entity_construct(void *, s32);

void *SaruCar2Entity_create(s32 arg0) {
    void *p = func_0041B800(0xC30);
    SaruCar2Entity_construct(p, arg0);
    return p;
}
