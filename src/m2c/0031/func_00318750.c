#include "common.h"

s32 func_001013EC();                             /* extern */
struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);         /* extern */

s32 func_00318750(s32 *arg0, s32 arg1) {
    s32 n = 0;
    s32 *p;
    s32 i;
    if (arg1 > 0) {
        p = arg0;
        i = arg1;
        do {
            i--;
            if (func_001013EC(*p) == 0) {
                n++;
            }
            p++;
        } while (i != 0);
    }
    return n;
}
