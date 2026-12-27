#include "common.h"
#include "m2c_macros.h"

typedef struct { f32 v[4]; } __attribute__((aligned(16))) V0039A92C;
/* Takes over the eye, the target and the sideways tilt that the last step computed, if there are new ones. */
void RobotCamera_update(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 0x98) != 0) {
        M2C_FIELD(arg0, V0039A92C *, 0x30) = M2C_FIELD(arg0, V0039A92C *, 0xA0);
        M2C_FIELD(arg0, V0039A92C *, 0x40) = M2C_FIELD(arg0, V0039A92C *, 0xB0);
        M2C_FIELD(arg0, f32 *, 0x80) = M2C_FIELD(arg0, f32 *, 0x9C);
        M2C_FIELD(arg0, u8 *, 0x98) = 0U;
    }
}
