#include "common.h"
#include "m2c_macros.h"

s32 monkey_MonkeyPart_getProfile(void *arg0) {
    return M2C_FIELD(M2C_FIELD(M2C_FIELD(arg0, void **, 4), void **, 0x60), s32 *, 8);
}
