#include "common.h"
#include "m2c_macros.h"

M2C_UNK _ZdlPv(void *);                             /* extern */
M2C_UNK func_00332428(s32, M2C_UNK);                /* extern */
M2C_UNK func_00344EA4(s32, f32);                    /* extern */
M2C_UNK func_00351358(void *);                      /* extern */
extern M2C_UNK D_006B1BC0;
extern M2C_UNK D_006B35D0;

static inline __attribute__((always_inline)) void destroy(void *arg0, int release) {
    s32 temp_s0;

    temp_s0 = M2C_FIELD(arg0, s32 *, 0x20);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B35D0;
    func_00344EA4(temp_s0, 1.5f);
    func_00332428(temp_s0 + 0x2E8, 1);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B1BC0;
    func_00351358(arg0);
    if (release)
        _ZdlPv(arg0);
}

void func_005A7E9C(void *arg0) {
    destroy(arg0, 0);
}

void func_005A7F0C(void *arg0) {
    destroy(arg0, 1);
}
