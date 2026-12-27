#include "common.h"
#include "m2c_macros.h"
#include "game/entity/parts.h"

s32 PlayerGrip_findTarget(s32);
extern Entity *currentPlayer;
extern s128 D_00710DD0; /* After the grab delay expires, asks the hanger to select the first target with an active trigger and reports whether
 * it found one. */
/* "iHanger" */

s32 PlayerBody_canGrabHanger(void *arg0) {
    HangerPart *hanger;
    s32 var_t7;
    s32 var_v0;

    var_t7 = 1;
    if (M2C_FIELD(arg0, f32 *, 0x834) != 0.0f) {
        var_t7 = 0;
    }
    if ((var_t7 & 0xFF) && (hanger = currentPlayer->vtable->query(currentPlayer, D_00710DD0), (hanger != 0))) {
        var_v0 = PlayerGrip_findTarget(hanger);
    } else {
        var_v0 = 0;
    }
    return var_v0;
}
