#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00377EE0();
M2C_UNK func_00378190();
M2C_UNK func_00378D08();
M2C_UNK func_0041A3B0();
extern void *VLocalIdleState_vtable;

static inline __attribute__((always_inline)) void destroy(void ***arg0, int release) {
    void ***var_s0;

    var_s0 = arg0;
    M2C_FIELD(var_s0, void ***, 0) = &VLocalIdleState_vtable;
    func_00377EE0(M2C_FIELD(arg0, s32 *, 0x14) + 0xA0);
    func_00378D08((u8 *)var_s0 + 0x40);
    func_00378190(var_s0);
    if (release)
        func_0041A3B0(var_s0);
    return;
}

void VLocalIdleState_destruct(void ***arg0) {
    destroy(arg0, 0);
}

void VLocalIdleState_delete(void ***arg0) {
    destroy(arg0, 1);
}
