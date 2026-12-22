#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);      /* extern */
s32 func_0036F508();         /* extern */
extern M2C_UNK D_00698E48;

s32 func_001AE5A0(s32 *arg0, s32 arg1) {
    s32 r;
    s32 sum;
    s32 i;
    s32 j;

    sum = 0;
    for (j = 0; j < arg1; j++) {
        sum += arg0[j];
    }
    r = func_0036F508(&D_00698E48, 0, sum);
    sum = 0;
    for (i = 0; i < arg1; i++) {
        sum += arg0[i];
        if (r < sum) {
            return i;
        }
    }
    return -1;
}
