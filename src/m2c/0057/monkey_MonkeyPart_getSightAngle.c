#include "common.h"
#include "m2c_macros.h"

f32 senses_getSightAngle(s32);

f32 monkey_MonkeyPart_getSightAngle(void *arg0) {
    return senses_getSightAngle(M2C_FIELD(M2C_FIELD(M2C_FIELD(arg0, void **, 4), void **, 0x60), s32 *, 0x20));
}
