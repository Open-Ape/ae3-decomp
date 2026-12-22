#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);      /* extern */
s32 sceClose(s32);                                  /* extern */
s32 sceOpen(s32, s32, M2C_UNK);                     /* extern */

s32 func_001DC920(s32 arg0, s32 *arg1, s32 arg2) {
    s32 temp_v0;

    temp_v0 = sceOpen(arg2, 0x602, 0x1FF);
    *arg1 = temp_v0;
    if (temp_v0 >= 0) {
        sceClose(temp_v0);
    }
    return 1;
}
