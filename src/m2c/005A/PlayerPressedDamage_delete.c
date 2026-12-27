#include "common.h"
#include "m2c_macros.h"
void _ZdlPv(void *);
s32 PlayerBody_setUntouchable(s32, f32);
void PlayerState_deleteInner();
extern s32 PlayerState_vtable;
extern s32 PlayerPressedDamage_vtable;

void PlayerPressedDamage_delete(void *arg0) {
    int handle = M2C_FIELD(arg0, s32 *, 0x20);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &PlayerPressedDamage_vtable;
    PlayerBody_setUntouchable(handle, 1.5f);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &PlayerState_vtable;
    PlayerState_deleteInner(arg0);
    _ZdlPv(arg0);
}
