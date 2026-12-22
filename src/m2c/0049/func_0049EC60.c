#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);   /* extern */

void func_0049EC60(void *arg0, f32 *arg1, f32 *arg2, f32 *arg3) {
    *arg1 = (f32) M2C_FIELD(arg0, u8 *, 0x3C);
    *arg2 = (f32) M2C_FIELD(arg0, u8 *, 0x3D);
    *arg3 = (f32) M2C_FIELD(arg0, u8 *, 0x3E);
}
