#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0016525C(void *, M2C_UNK);             /* extern */
M2C_UNK func_00325A74(M2C_UNK **);                  /* extern */
M2C_UNK func_00345370(s32);                         /* extern */
M2C_UNK func_003555C4(s32);                         /* extern */
M2C_UNK func_0041A3B0(M2C_UNK **);                  /* extern */
extern void *D_00697154;
extern M2C_UNK D_006B2130;

static inline __attribute__((always_inline)) void destroy(M2C_UNK **arg0, int release) {
    s32 temp_s1;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B2130;
    temp_s1 = M2C_FIELD(arg0, s32 *, 0x20);
    func_003555C4(temp_s1 + 0x10);
    func_00345370(temp_s1);
    func_0016525C(D_00697154 + 0xC8, 1);
    func_00325A74(arg0);
    if (release)
        func_0041A3B0(arg0);
}

void func_0058BC0C(M2C_UNK **arg0) {
    destroy(arg0, 0);
}

void func_0058BC70(M2C_UNK **arg0) {
    destroy(arg0, 1);
}
