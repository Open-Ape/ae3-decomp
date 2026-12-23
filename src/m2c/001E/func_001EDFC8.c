#include "common.h"
#include "m2c_macros.h"

u8 func_001EDFC8(void *arg0) {
    M2C_FIELD(M2C_FIELD(arg0, void **, 0), void (**)(void *), 0xC)(arg0);
    return M2C_FIELD(M2C_FIELD(arg0, void **, 4), u8 *, 4);
}
