#include "common.h"
#include "m2c_macros.h"

s32 func_0038AA78(M2C_UNK *, M2C_UNK);              /* extern */
extern M2C_UNK D_00699D38;

#ifdef VERSION_SCPS_15096
s32 func_JP_001E0920(void);
#endif

s32 func_001E4940(void *arg0) {
    s32 var_v0;

    var_v0 = 0;
    if (M2C_FIELD(M2C_FIELD(arg0, void **, 0x18), u8 *, 0x238) != 0) {
#ifdef VERSION_SCPS_15096
        var_v0 = func_JP_001E0920();
#else
        var_v0 = func_0038AA78(&D_00699D38, 0) == 9;
#endif
    }
    return var_v0;
}
