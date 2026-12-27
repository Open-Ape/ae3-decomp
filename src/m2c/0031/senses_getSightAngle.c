#include "common.h"
#include "m2c_macros.h"

f32 senses_getSightAngle(void ***arg0) {
    return M2C_FIELD(**arg0, f32 *, 0x37C) * 0.01745329f;
}
