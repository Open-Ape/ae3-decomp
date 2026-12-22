#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);      /* extern */
extern M2C_UNK D_006B0BC0;

void func_005580A4(void *arg0, s32 arg1, void *arg2) {
    M2C_FIELD(arg0, s32 *, 4) = arg1;
    M2C_FIELD(arg0, s128 *, 0x10) = (s128) M2C_FIELD(arg2, s128 *, 0);
    M2C_FIELD(arg0, s32 *, 0x58) = 0;
    M2C_FIELD(arg0, s32 *, 0x54) = 0;
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B0BC0;
    M2C_FIELD(arg0, s128 *, 0x20) = (s128) M2C_FIELD(arg2, s128 *, 0x10);
}
