#include "common.h"
#include "m2c_macros.h"

s32 func_004A0E70(s8 **, s8 *);                       /* extern */
extern M2C_UNK D_006A6680;

void func_001794BC(void *arg0, s8 *arg1) {
    M2C_FIELD(arg0, s32 *, 0x68) = func_004A0E70(&D_006A6680, arg1);
}
