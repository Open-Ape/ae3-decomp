#include "common.h"
#include "m2c_macros.h"

extern f32 D_00697008;

f32 PlayerBody_getMotionLength(void *arg0) {
    return M2C_FIELD(M2C_FIELD(M2C_FIELD(M2C_FIELD(M2C_FIELD(M2C_FIELD(arg0, void **, 0x2E4), void **, 4), void **, 4), void **, 8), void **, 0x148), f32 *, 0x24) * D_00697008;
}
