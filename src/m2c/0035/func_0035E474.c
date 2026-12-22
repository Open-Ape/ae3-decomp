#include "common.h"

extern void *D_00742C48[];

s32 func_0035E474(u32 arg0) {
    s32 var_v0;

    var_v0 = 0;
    if (arg0 >= 2U) {
        goto block_2;
    }
#ifdef VERSION_SCPS_15096
    var_v0 = func_0035DBFC(D_00742C48[arg0 + 9]);
#else
    var_v0 = func_0035DBFC(D_00742C48[arg0 + 25]);
#endif
block_2:
    return var_v0;
}
