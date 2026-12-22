#include "common.h"
#include "m2c_macros.h"

s32 func_0012FF24();                  /* extern */
s32 func_0036F508();     /* extern */
void (**func_00498AB8(M2C_UNK))();                  /* extern */
extern M2C_UNK D_00698E48;
extern M2C_UNK *D_006A5AAC;

s32 func_001317FC(void) {
    s32 r;
    s32 i = 0;

    do {
        r = func_0036F508(&D_00698E48, 0, 0x14);
        if (!(i++ < 0x78)) {
            r = 0;
            break;
        }
    } while (func_0012FF24(D_006A5AAC, r) == 0);
    return r;
}
