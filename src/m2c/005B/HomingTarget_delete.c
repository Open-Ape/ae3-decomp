#include "common.h"
#include "m2c_macros.h"

M2C_UNK EntityHandle_destruct();
M2C_UNK HomingTarget_showSight();
M2C_UNK operator_delete();
extern s32 AimTarget_vtable;
extern s32 HomingTarget_vtable;

static inline __attribute__((always_inline)) void destroy(s32 **arg0, int release) {
    s32 **var_s0;

    *arg0 = &HomingTarget_vtable;
    var_s0 = arg0;
    HomingTarget_showSight(arg0, 0);
    *var_s0 = &AimTarget_vtable;
    EntityHandle_destruct((u8 *)var_s0 + 0x60);
    if (release)
        operator_delete(var_s0);
    return;
}

/* Destroys the mark on an enemy and removes its sight from the screen. */
void HomingTarget_destruct(s32 **arg0) {
    destroy(arg0, 0);
}

/* Destroys the mark on an enemy with its sight and frees its memory. */
void HomingTarget_delete(s32 **arg0) {
    destroy(arg0, 1);
}
