#include "common.h"
#include "quadword_pair.h"
#include "m2c_macros.h"

s32 *func_0036D6F4(s32, const QuadwordPair *);                            /* extern */

s32 func_003713F8(void *table, const QuadwordPair *key) {
    s32 *temp_v0;
    s32 var_t7;

    temp_v0 = func_0036D6F4(*(s32 *)table, key);
    var_t7 = 0;
    if (temp_v0 != NULL) {
        var_t7 = *temp_v0;
    }
    return var_t7;
}
