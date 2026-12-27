#include "common.h"
#include "m2c_macros.h"

s128 *PathMotion_getPosition();

void DraggingState_onFirstUpdate(void *arg0) {
    M2C_FIELD(arg0, s128 *, 0x50) = (s128) *PathMotion_getPosition(M2C_FIELD(M2C_FIELD(arg0, void **, 0x14), void **, 0x14));
    M2C_FIELD(arg0, f32 *, 0x40) = (f32) M2C_FIELD(M2C_FIELD(arg0, void **, 0x14), f32 *, 0x40);
}
