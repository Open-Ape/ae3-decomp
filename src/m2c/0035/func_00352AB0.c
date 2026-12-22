#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00352CA4();                            /* extern */
M2C_UNK func_0041A3B0(M2C_UNK **);                  /* extern */
M2C_UNK func_0041A3D8(s32);                         /* extern */
extern M2C_UNK D_006B3C10;

static inline __attribute__((always_inline)) void destroy(M2C_UNK **arg0, int release) {
    s32 temp_t7;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B3C10;
    func_00352CA4();
    temp_t7 = M2C_FIELD(arg0, s32 *, 4);
    if (temp_t7 != 0) {
        func_0041A3D8(temp_t7);
    }
    if (release)
        func_0041A3B0(arg0);
}

void func_00352A28(M2C_UNK **arg0) {
    destroy(arg0, 0);
}

void func_00352A6C(M2C_UNK **arg0) {
    destroy(arg0, 0);
}

void func_00352AB0(M2C_UNK **arg0) {
    destroy(arg0, 1);
}
