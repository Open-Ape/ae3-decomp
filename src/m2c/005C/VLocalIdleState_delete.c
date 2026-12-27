#include "common.h"
#include "m2c_macros.h"

M2C_UNK InfTransmitter_turnOff();
M2C_UNK EntityState_destruct_base();
M2C_UNK EntityOwnedEffectList_destruct();
M2C_UNK operator_delete();
extern void *VLocalIdleState_vtable;

static inline __attribute__((always_inline)) void destroy(void ***arg0, int release) {
    void ***var_s0;

    var_s0 = arg0;
    M2C_FIELD(var_s0, void ***, 0) = &VLocalIdleState_vtable;
    InfTransmitter_turnOff(M2C_FIELD(arg0, s32 *, 0x14) + 0xA0);
    EntityOwnedEffectList_destruct((u8 *)var_s0 + 0x40);
    EntityState_destruct_base(var_s0);
    if (release)
        operator_delete(var_s0);
    return;
}

void VLocalIdleState_destruct(void ***arg0) {
    destroy(arg0, 0);
}

void VLocalIdleState_delete(void ***arg0) {
    destroy(arg0, 1);
}
