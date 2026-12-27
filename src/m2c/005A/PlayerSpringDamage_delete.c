#include "common.h"
#include "m2c_macros.h"

M2C_UNK PlayerBody_setUntouchable(s32, f32);
void PlayerState_deleteInner(void *);
void _ZdlPv(void *);
M2C_UNK CameraRequest_destruct_base(void *);
extern M2C_UNK PlayerState_vtable;
extern M2C_UNK PlayerSpringDamage_vtable;
extern M2C_UNK PlayerSpringDamageCamera_vtable;

static inline __attribute__((always_inline)) void destroy(void *arg0, int release) {
    s32 value = M2C_FIELD(arg0, s32 *, 0x20);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &PlayerSpringDamage_vtable;
    PlayerBody_setUntouchable(value, 1.5f);
    M2C_FIELD(arg0, M2C_UNK **, 0x50) = &PlayerSpringDamageCamera_vtable;
    CameraRequest_destruct_base(arg0 + 0x50);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &PlayerState_vtable;
    PlayerState_deleteInner(arg0);
    if (release)
        _ZdlPv(arg0);
}

void PlayerSpringDamage_destruct(void *arg0) {
    destroy(arg0, 0);
}

void PlayerSpringDamage_delete(void *arg0) {
    destroy(arg0, 1);
}
