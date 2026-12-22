#include "common.h"
#include "m2c_macros.h"

void *func_00164C7C();                      /* extern */
s32 func_001651E4();                                /* extern */
struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *); /* extern */
extern s32 D_0063D570;

void func_00165410(u16 *arg0, f32 fparg0) {
    if (func_001651E4(arg0) != 0) {
        M2C_FIELD(func_00164C7C(D_0063D570, *arg0), f32 *, 0xA4) = fparg0;
    }
}
