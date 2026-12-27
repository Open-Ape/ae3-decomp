#include "common.h"
#include "m2c_macros.h"

f32 PlayerBody_getRightLength(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 0x47D) == 0) {
        return M2C_FIELD(M2C_FIELD(arg0, void **, 0x41C), f32 *, 0xD0);
    }
    return 0.0f;
}
