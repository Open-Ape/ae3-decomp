#include "common.h"

s32 func_0017C9E4();                              /* extern */
struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);         /* extern */

s32 func_0017C9FC(s8 *arg0, s8 *arg1) {
    s32 t;

    while (func_0017C9E4(*arg0) != 0) {
        t = func_0017C9E4(*arg0);
        arg0++;
        if (t != func_0017C9E4(*arg1++)) {
            return 0;
        }
    }
    t = func_0017C9E4(*arg0);
    t ^= func_0017C9E4(*arg1);
    return t == 0;
}
