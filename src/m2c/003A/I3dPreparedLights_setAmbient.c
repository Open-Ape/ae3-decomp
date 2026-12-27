#include "common.h"

/* Takes over the light that comes from everywhere; always returns 0. */
s32 I3dPreparedLights_setAmbient(s128 *arg0, s128 *arg1) {
    *arg0 = *arg1;
    return 0;
}
