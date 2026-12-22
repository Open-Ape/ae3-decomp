#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);   /* extern */
extern M2C_UNK D_006B1200;

void func_0056A2B0(void *arg0, s32 arg1, s128 arg2) {
    M2C_FIELD(arg0, s32 *, 4) = arg1;
    M2C_FIELD(arg0, s128 *, 0x10) = arg2;
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B1200;
    M2C_FIELD(arg0, s32 *, 0x20) = 0;
}
