#include "common.h"
#include "m2c_macros.h"

/* Returns the general volume factor for sound effects from sound_config.exdb. */
f32 SoundConfig_getEffectVolume(void **arg0) {
    return M2C_FIELD(*arg0, f32 *, 0x1C);
}
