#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001F0268(s32);                         /* extern */
s32 func_003704E8(s32);                             /* extern */
s32 func_0037052C(s32);                             /* extern */
M2C_UNK func_0041A3B0(M2C_UNK **);                  /* extern */
M2C_UNK func_005210E0(M2C_UNK **);                  /* extern */
extern M2C_UNK D_006AF938;

static inline __attribute__((always_inline)) void destroy(M2C_UNK **arg0, int release) {
    M2C_UNK **temp_s0;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006AF938;
    if (func_0037052C(M2C_FIELD(arg0, s32 *, 8)) & 0xFF) {
        func_001F0268(func_003704E8(M2C_FIELD(arg0, s32 *, 8)));
    }
    temp_s0 = M2C_FIELD(arg0, M2C_UNK ***, 4);
    if (temp_s0 != NULL) {
        func_005210E0(temp_s0);
        func_0041A3B0(temp_s0);
    }
    if (release)
        func_0041A3B0(arg0);
}

void func_002890F4(M2C_UNK **arg0) {
    destroy(arg0, 0);
}

void func_00289160(M2C_UNK **arg0) {
    destroy(arg0, 0);
}

void func_002891CC(M2C_UNK **arg0) {
    destroy(arg0, 1);
}
