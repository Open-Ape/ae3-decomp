#include "common.h"
#include "m2c_macros.h"

extern f32 D_00697008;
#ifdef VERSION_SCPS_15096
extern f32 D_0069700C;
#endif

f32 func_00344DC4(void *arg0) {
#ifdef VERSION_SCPS_15096
    return M2C_FIELD(M2C_FIELD(M2C_FIELD(M2C_FIELD(M2C_FIELD(M2C_FIELD(arg0, void **, 0x2E4), void **, 4), void **, 4), void **, 8), void **, 0x148), f32 *, 0x30) * D_00697008 * D_0069700C;
#else
    return M2C_FIELD(M2C_FIELD(M2C_FIELD(M2C_FIELD(M2C_FIELD(M2C_FIELD(arg0, void **, 0x2E4), void **, 4), void **, 4), void **, 8), void **, 0x148), f32 *, 0x30) * D_00697008;
#endif
}
