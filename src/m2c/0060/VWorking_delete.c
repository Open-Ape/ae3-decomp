#include "common.h"
#include "m2c_macros.h"

M2C_UNK _ZdlPv(M2C_UNK **);
M2C_UNK func_0020BC3C(s32, M2C_UNK, f32);
s32 func_003216BC();
M2C_UNK func_00378190(M2C_UNK **);
extern M2C_UNK VWorking_vtable;

static inline __attribute__((always_inline)) void destroy(M2C_UNK **arg0, int release) {
    *arg0 = &VWorking_vtable;
    func_0020BC3C(func_003216BC(), 0, 0.9f);
    func_00378190(arg0);
    if (release)
        _ZdlPv(arg0);
}

void VWorking_destruct(M2C_UNK **arg0) {
    destroy(arg0, 0);
}

void VWorking_delete(M2C_UNK **arg0) {
    destroy(arg0, 1);
}
