#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0016525C(s32, M2C_UNK);                /* extern */
M2C_UNK func_0031C378(s32);                         /* extern */
M2C_UNK func_00349CB8(s32, M2C_UNK);                /* extern */
M2C_UNK func_00351358(M2C_UNK **);                  /* extern */
M2C_UNK func_0041A3B0(M2C_UNK **);                  /* extern */
extern s32 D_006971E0;
extern s32 D_00697CF8;
extern M2C_UNK D_006B1BC0;
extern M2C_UNK D_006B2D20;

static inline __attribute__((always_inline)) void destroy(M2C_UNK **arg0, int release) {
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B2D20;
    func_00349CB8(M2C_FIELD(arg0, s32 *, 0x20) + 0x3D0, 0);
    func_0016525C(D_006971E0 + 0xC0, 0);
    func_0031C378(D_00697CF8);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B1BC0;
    func_00351358(arg0);
    if (release)
        func_0041A3B0(arg0);
}

void func_0059A25C(M2C_UNK **arg0) {
    destroy(arg0, 0);
}

void func_0059A2CC(M2C_UNK **arg0) {
    destroy(arg0, 1);
}
