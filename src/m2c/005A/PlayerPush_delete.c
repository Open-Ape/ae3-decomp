#include "common.h"
#include "m2c_macros.h"

M2C_UNK Costume_showWeapon(s32, M2C_UNK);
M2C_UNK PlayerState_deleteInner(M2C_UNK **);
M2C_UNK operator_delete(M2C_UNK **);
extern M2C_UNK PlayerState_vtable;
extern M2C_UNK PlayerPush_vtable;

static inline __attribute__((always_inline)) void destroy(M2C_UNK **arg0, int release) {
    M2C_FIELD(arg0, M2C_UNK **, 0) = &PlayerPush_vtable;
    Costume_showWeapon(M2C_FIELD(M2C_FIELD(arg0, void **, 0x20), s32 *, 4), 1);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &PlayerState_vtable;
    PlayerState_deleteInner(arg0);
    if (release)
        operator_delete(arg0);
}

/* Ends pushing: the weapon that was hidden is shown again. */
void PlayerPush_destruct(M2C_UNK **arg0) {
    destroy(arg0, 0);
}

/* Ends pushing and frees the memory of the state. */
void PlayerPush_delete(M2C_UNK **arg0) {
    destroy(arg0, 1);
}
