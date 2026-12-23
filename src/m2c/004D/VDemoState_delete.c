#include "common.h"
#include "m2c_macros.h"

M2C_UNK entities_clearRunsAlways();
M2C_UNK func_003622A8(s32, M2C_UNK);
s32 func_0037052C(s32);
M2C_UNK func_00378190(M2C_UNK **);
M2C_UNK func_0041A3B0(M2C_UNK **);
extern M2C_UNK VDemoState_vtable;

static inline __attribute__((always_inline)) void destroy(M2C_UNK **arg0, int release) {
    void *temp_s0;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &VDemoState_vtable;
    entities_clearRunsAlways();
    temp_s0 = M2C_FIELD(arg0, void **, 0x14);
    if (M2C_FIELD(temp_s0, u8 *, 0x3A2) != 0) {
        if (func_0037052C(M2C_FIELD(temp_s0, s32 *, 0x454)) & 0xFF) {
            func_003622A8(M2C_FIELD(temp_s0, s32 *, 0x454), 1);
        }
        M2C_FIELD(temp_s0, s32 *, 0x44C) = 0;
    }
    func_00378190(arg0);
    if (release)
        func_0041A3B0(arg0);
}

void VDemoState_destruct(M2C_UNK **arg0) {
    destroy(arg0, 0);
}

void VDemoState_delete(M2C_UNK **arg0) {
    destroy(arg0, 1);
}
