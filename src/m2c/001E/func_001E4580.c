#include "common.h"
#include "m2c_macros.h"

f32 func_001E4580(void *arg0) {
    void *temp_t7;

    temp_t7 = M2C_FIELD(arg0, void **, 0x18);
#ifdef VERSION_SCPS_15096
    return M2C_FIELD(temp_t7, f32 *, 0x100) + M2C_FIELD(temp_t7, f32 *, 0x108);
#else
    return M2C_FIELD(temp_t7, f32 *, 0x108) + M2C_FIELD(temp_t7, f32 *, 0x110);
#endif
}
