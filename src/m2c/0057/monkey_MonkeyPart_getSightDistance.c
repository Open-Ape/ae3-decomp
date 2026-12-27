#include "common.h"
#include "m2c_macros.h"

f32 senses_getSightDistance(s32);

f32 monkey_MonkeyPart_getSightDistance(void *arg0) {
    return senses_getSightDistance(M2C_FIELD(M2C_FIELD(M2C_FIELD(arg0, void **, 4), void **, 0x60), s32 *, 0x20));
}
