#include "common.h"
#include "m2c_macros.h"
#include "motion_time.h"


f32 PlayerBody_getMotionFrame(void *arg0) {
    return motionFrames(M2C_FIELD(M2C_FIELD(M2C_FIELD(M2C_FIELD(M2C_FIELD(M2C_FIELD(arg0, void **, 0x2E4), void **, 4), void **, 4), void **, 8), void **, 0x148), f32 *, 0x30));
}
