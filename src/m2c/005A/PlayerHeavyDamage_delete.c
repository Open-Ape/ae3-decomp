#include "common.h"
#include "m2c_macros.h"

M2C_UNK _ZdlPv(void *);
M2C_UNK PlayerFace_setMood(s32, M2C_UNK);
M2C_UNK PlayerBody_setUntouchable(s32, f32);
M2C_UNK PlayerState_deleteInner(void *);
extern M2C_UNK PlayerState_vtable;
extern M2C_UNK PlayerHeavyDamage_vtable;

static inline __attribute__((always_inline)) void destroy(void *arg0, int release) {
    s32 temp_s0;

    temp_s0 = M2C_FIELD(arg0, s32 *, 0x20);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &PlayerHeavyDamage_vtable;
    PlayerBody_setUntouchable(temp_s0, 1.5f);
    PlayerFace_setMood(temp_s0 + 0x2E8, 1);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &PlayerState_vtable;
    PlayerState_deleteInner(arg0);
    if (release)
        _ZdlPv(arg0);
}

void PlayerHeavyDamage_destruct(void *arg0) {
    destroy(arg0, 0);
}

void PlayerHeavyDamage_delete(void *arg0) {
    destroy(arg0, 1);
}
