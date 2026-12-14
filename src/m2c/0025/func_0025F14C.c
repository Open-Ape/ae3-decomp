#include "common.h"

s32 *func_0050ED80(s32 arg0, s32 id);

s32 func_0025F14C(s32 *arg0, s32 id) {
    s32 *temp_v0;
    s32 var_t7;

    temp_v0 = func_0050ED80(*arg0, id);
    var_t7 = -1;
    if (temp_v0 != NULL) {
        var_t7 = *temp_v0;
    }
    return var_t7;
}
