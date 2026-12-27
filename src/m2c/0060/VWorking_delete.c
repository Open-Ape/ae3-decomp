#include "common.h"
#include "m2c_macros.h"

M2C_UNK _ZdlPv(M2C_UNK **);
M2C_UNK cameras_change(s32, M2C_UNK, f32);
s32 playerCamera_find();
M2C_UNK EntityState_destruct_base(M2C_UNK **);
extern M2C_UNK VWorking_vtable;

static inline __attribute__((always_inline)) void destroy(M2C_UNK **arg0, int release) {
    *arg0 = &VWorking_vtable;
    cameras_change(playerCamera_find(), 0, 0.9f);
    EntityState_destruct_base(arg0);
    if (release)
        _ZdlPv(arg0);
}

void VWorking_destruct(M2C_UNK **arg0) {
    destroy(arg0, 0);
}

void VWorking_delete(M2C_UNK **arg0) {
    destroy(arg0, 1);
}
