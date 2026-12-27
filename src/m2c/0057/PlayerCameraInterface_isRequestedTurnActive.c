#include "common.h"
#include "m2c_macros.h"

f32 Tween_getPart(void *, f32);

/* Reports whether a requested turn has progressed beyond its start and has yet to reach its end. */
s32 PlayerCameraInterface_isRequestedTurnActive(void *arg0) {
    f32 temp_f0;
    s32 var_v0;
    void *temp_a0;

    temp_a0 = M2C_FIELD(arg0, void **, 8);
    temp_f0 = Tween_getPart(temp_a0 + 0x430, M2C_FIELD(temp_a0, f32 *, 0x430));
    var_v0 = 0;
    if ((temp_f0 > 0.0f) && (temp_f0 < 1.0f)) {
        var_v0 = 1;
    }
    return var_v0 & 0xFF;
}
