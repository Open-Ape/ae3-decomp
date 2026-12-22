#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);      /* extern */
M2C_UNK func_003622A8(s32, M2C_UNK);                /* extern */
s32 func_0037052C(s32);                             /* extern */
extern M2C_UNK D_006B0C40;
extern M2C_UNK D_006B0CB0;

void func_0055AED4(void *arg0) {
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B0CB0;
    if (func_0037052C(M2C_FIELD(arg0, s32 *, 0x84)) & 0xFF) {
        func_003622A8(M2C_FIELD(arg0, s32 *, 0x84), 1);
    }
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B0C40;
}
