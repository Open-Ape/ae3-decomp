#include "common.h"
#include "m2c_macros.h"

extern s32 (*DebugPrimitive_vtable)(M2C_UNK **, s32);
extern s32 (*DebugPrimitive_Cylinder_vtable)(M2C_UNK **, s32);

/* Whether the marker is still visible and stays in the queue for the next picture. */
s32 DebugPrimitive_FadingMarker_isAlive(void *arg0) {
    s32 var_v0;

    var_v0 = 1;
    if (!(M2C_FIELD(arg0, f32 *, 0x40) >= 0.0f)) {
        var_v0 = 0;
    }
    return var_v0;
}
