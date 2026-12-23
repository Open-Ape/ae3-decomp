#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0020B944(s32);
void func_0037D6B8(void *);
extern M2C_UNK Entity_vtable;
extern M2C_UNK LimitCameraEntity_vtable;

void LimitCameraEntity_destruct(void *arg0) {
    s32 temp_t6;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &LimitCameraEntity_vtable;
    temp_t6 = M2C_FIELD(arg0, s32 *, 0x12C);
    if (temp_t6 != 0) {
        func_0020B944(temp_t6);
    }
    func_0037D6B8(arg0 + 0x1D0);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &Entity_vtable;
}
