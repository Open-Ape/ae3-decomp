#include "common.h"
#include "m2c_macros.h"

M2C_UNK _ZdlPv(M2C_UNK **);                         /* extern */
M2C_UNK func_0020BC3C(s32, M2C_UNK, f32);           /* extern */
s32 func_003216BC();                                /* extern */
M2C_UNK func_00378190(M2C_UNK **);                  /* extern */
extern M2C_UNK D_006B6C58;

static inline __attribute__((always_inline)) void destroy(M2C_UNK **arg0, int release) {
    *arg0 = &D_006B6C58;
    func_0020BC3C(func_003216BC(), 0, 0.9f);
    func_00378190(arg0);
    if (release)
        _ZdlPv(arg0);
}

void func_0060EF6C(M2C_UNK **arg0) {
    destroy(arg0, 0);
}

void func_0060EFBC(M2C_UNK **arg0) {
    destroy(arg0, 1);
}
