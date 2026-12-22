#include "common.h"
#include "m2c_macros.h"

extern s32 (*D_006AF100)(void *, s32);
extern s32 (*D_006AF178)(void *, s32);

f32 func_002540B4(void **arg0) {
    return M2C_FIELD(*arg0, f32 *, 0xF4);
}
