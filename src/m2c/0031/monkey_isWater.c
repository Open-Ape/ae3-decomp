#include "common.h"
#include "m2c_macros.h"

s32 *attrVolumes_find();
struct Name;

s32 monkey_isWater(u128 arg0) {
    s32 *temp_v0;
    s32 var_t7;

    temp_v0 = attrVolumes_find(arg0);
    var_t7 = 0;
    if (temp_v0 != NULL) {
        var_t7 = *temp_v0 == 1;
    }
    return var_t7;
}
