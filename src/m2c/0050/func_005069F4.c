#include "common.h"
#include "m2c_macros.h"

extern s32 (*D_006AF178)(M2C_UNK **, s32);
extern s32 (*D_006AF240)(M2C_UNK **, s32);

s32 func_005069F4(void *arg0) {
    s32 var_v0;

    var_v0 = 1;
    if (!(M2C_FIELD(arg0, f32 *, 0x40) >= 0.0f)) {
        var_v0 = 0;
    }
    return var_v0;
}
