#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00344EA4(s32, f32);
void func_00351358(void *);
void _ZdlPv(void *);
M2C_UNK func_003214CC(void *);
extern M2C_UNK D_006B1BC0;
extern M2C_UNK D_006B34B0;
extern M2C_UNK D_006B34D0;

static inline __attribute__((always_inline)) void destroy(void *arg0, int release) {
    s32 value = M2C_FIELD(arg0, s32 *, 0x20);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B34B0;
    func_00344EA4(value, 1.5f);
    M2C_FIELD(arg0, M2C_UNK **, 0x50) = &D_006B34D0;
    func_003214CC(arg0 + 0x50);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B1BC0;
    func_00351358(arg0);
    if (release)
        _ZdlPv(arg0);
}

void func_005A9B54(void *arg0) {
    destroy(arg0, 0);
}

void func_005A9BBC(void *arg0) {
    destroy(arg0, 1);
}
