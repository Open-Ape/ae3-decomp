#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001E3FD4();              /* extern */
M2C_UNK func_001F0268();                      /* extern */
void *func_003704E8();                           /* extern */
s32 func_0037052C();                             /* extern */

void func_004CC694(s32 *);

void func_004CC7BC(s32 *arg0) {
    s32 i;

    switch (arg0[3]) {
    case 0:
        if (arg0[0] > 0) {
            func_004CC694(arg0);
            arg0[3] = 1;
            arg0[1] = arg0[0];
            arg0[2] = 0;
        }
        break;
    case 1:
        if (++arg0[2] == 10) {
            for (i = 30; i < 40; i++) {
                func_001E3FD4(func_003704E8(arg0[5]), i);
            }
        }
        if (arg0[1] != arg0[0]) {
            if (func_0037052C(arg0[5]) & 0xFF) {
                func_001F0268(func_003704E8(arg0[5]));
            }
            arg0[3] = 2;
            arg0[4] = 50;
        }
        break;
    case 2:
        if (--arg0[4] <= 0) {
            arg0[3] = 0;
        }
        break;
    }
}
