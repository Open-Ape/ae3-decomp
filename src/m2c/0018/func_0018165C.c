#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);         /* extern */
s32 func_0036F508();         /* extern */
extern M2C_UNK D_00698E48;

s32 func_0018165C(s32 *arg0, s32 arg1) {
    s32 total;
    s32 r;
    s32 i;
    s32 *p;

    total = 0;
    p = arg0;
    for (i = 0; i < arg1; i++) {
        total += *p++;
    }
    if (total == 0) {
        return -1;
    }
    r = func_0036F508(&D_00698E48, 0, total);
    total = 0;
    for (i = 0; i < arg1; i++) {
        total += arg0[i];
        if (r < total) {
            return i;
        }
    }
    return -1;
}
