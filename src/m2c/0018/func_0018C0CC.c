#include "common.h"
#include "m2c_macros.h"

s32 func_001651E4();                       /* extern */
void *func_0016533C();                     /* extern */
struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);   /* extern */

s32 func_0018C0CC(M2C_UNK *arg0, s32 arg1) {
    s32 *temp_v0;
    s32 ret;

    if (func_001651E4(arg0) == 0) {
        ret = 0;
    } else {
        temp_v0 = func_0016533C(arg0);
        temp_v0[1] = arg1;
        temp_v0[0] = 2;
        ret = func_0018C080(arg0);
    }
    return ret;
}
