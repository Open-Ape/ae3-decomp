#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_003214CC(void *);
void func_00351358(void *);
M2C_UNK func_003555C4(s32);
M2C_UNK _ZdlPv(void *);                             /* extern */
extern f32 D_00635484;
extern M2C_UNK D_006B1BC0;
extern M2C_UNK D_006B2970;
extern M2C_UNK D_006B2990;

static inline __attribute__((always_inline)) void destroy(void *arg0, int release) {
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B2970;
    func_003555C4(M2C_FIELD(arg0, s32 *, 0x20) + 0x10);
    M2C_FIELD(arg0, M2C_UNK **, 0x9C) = &D_006B2990;
    M2C_FIELD(M2C_FIELD(arg0, void **, 0x2C), s32 *, 0x90) = (s32) (D_00635484 * 0.499999f * 0.016666666f);
    func_003214CC(arg0 + 0x9C);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B1BC0;
    func_00351358(arg0);
    if (release)
        _ZdlPv(arg0);
}

void func_0059580C(void *arg0) {
    destroy(arg0, 0);
}

void func_005958A4(void *arg0) {
    destroy(arg0, 1);
}
