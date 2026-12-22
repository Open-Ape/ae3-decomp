#include "common.h"
#include "m2c_macros.h"

s32 DIntr();                                        /* extern */
M2C_UNK func_0043FBF0();                            /* extern */

typedef struct { s32 a; s32 b; } Pair8;
void func_0051E92C(u8 *arg0, s32 arg1) {
    s32 intr;
    s32 i;
    Pair8 *p;

    intr = DIntr();
    p = (Pair8 *)arg0;
    i = 7;
    do {
        if (p[0x3B].b == arg1) {
            p[0x3B].b = 0;
        }
        i--;
        p++;
    } while (i >= 0);
    if (intr != 0) {
        func_0043FBF0();
    }
}
