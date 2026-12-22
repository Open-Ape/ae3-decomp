#include "common.h"
#include "m2c_macros.h"

s32 func_004A0E70(s8 **, s8 *);                       /* extern */
extern M2C_UNK D_006A6670;

void func_0017948C(void *arg0, s8 *arg1) {
    M2C_FIELD(arg0, s32 *, 0x64) = func_004A0E70(&D_006A6670, arg1);
}
