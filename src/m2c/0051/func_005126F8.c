#include "common.h"
#include "m2c_macros.h"

extern s32 (*D_006AF178)(M2C_UNK **, s32);
extern s32 (*D_006AF240)(M2C_UNK **, s32);

f32 func_005126F8(void *arg0) {
    return M2C_FIELD(M2C_FIELD(arg0, void **, 4), f32 *, 0x4C);
}
