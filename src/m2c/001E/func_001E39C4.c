#include "common.h"
#include "m2c_macros.h"

s128 func_001E39C4(M2C_UNK *arg0) {
#ifdef VERSION_SCPS_15096
    return M2C_FIELD(arg0, s128 *, 0x140);
#else
    return M2C_FIELD(arg0, s128 *, 0x120);
#endif
}
