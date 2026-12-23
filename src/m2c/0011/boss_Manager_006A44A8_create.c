#include "common.h"
#include "m2c_macros.h"

void *(***func_0015DCDC(s32, s32))(M2C_UNK);
void *func_0041B800(s32);
void boss_Manager_006A44A8_construct(void *, void *);

void *boss_Manager_006A44A8_create(void *arg0) {
    void *p = func_0041B800(0xA0);
    boss_Manager_006A44A8_construct(p, arg0);
    return p;
}
