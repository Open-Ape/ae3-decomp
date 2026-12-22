#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);   /* extern */

s32 func_00196A4C(void *arg0, s32 arg1) {
    s32 i;
    s32 *p;
    s32 n;

    i = 0;
    p = arg0;
    do {
        if (p[0x82C / 4] == arg1) {
            n = M2C_FIELD(arg0, s32 *, 0x828);
            p[0x82C / 4] = 0;
            M2C_FIELD(arg0, s32 *, 0x828) = n - 1;
            return 1;
        }
        i++;
        p++;
    } while (i < 16);
    return 0;
}
