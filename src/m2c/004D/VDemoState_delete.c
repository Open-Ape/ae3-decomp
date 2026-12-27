#include "common.h"
#include "m2c_macros.h"

M2C_UNK entities_clearRunsAlways();
M2C_UNK sound_stop(s32, M2C_UNK);
s32 SHandle_isAlive(s32);
M2C_UNK EntityState_destruct_base(M2C_UNK **);
M2C_UNK operator_delete(M2C_UNK **);
extern M2C_UNK VDemoState_vtable;

static inline __attribute__((always_inline)) void destroy(M2C_UNK **arg0, int release) {
    void *temp_s0;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &VDemoState_vtable;
    entities_clearRunsAlways();
    temp_s0 = M2C_FIELD(arg0, void **, 0x14);
    if (M2C_FIELD(temp_s0, u8 *, 0x3A2) != 0) {
        if (SHandle_isAlive(M2C_FIELD(temp_s0, s32 *, 0x454)) & 0xFF) {
            sound_stop(M2C_FIELD(temp_s0, s32 *, 0x454), 1);
        }
        M2C_FIELD(temp_s0, s32 *, 0x44C) = 0;
    }
    EntityState_destruct_base(arg0);
    if (release)
        operator_delete(arg0);
}

void VDemoState_destruct(M2C_UNK **arg0) {
    destroy(arg0, 0);
}

void VDemoState_delete(M2C_UNK **arg0) {
    destroy(arg0, 1);
}
