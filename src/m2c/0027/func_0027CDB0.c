#include "common.h"
#include "m2c_macros.h"

void **func_0027CCFC(s32, s32);                     /* extern */
s32 func_0027CDF8(void *, const void *);                                /* extern */

void **func_0027CDB0(s32 arg0, const void *key) {
    s32 temp_v0;

    temp_v0 = func_0027CDF8((void *)arg0, key);
    if (temp_v0 >= 0) {
        return func_0027CCFC(arg0, temp_v0);
    }
    return NULL;
}
