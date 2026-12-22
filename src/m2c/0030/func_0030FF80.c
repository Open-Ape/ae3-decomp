#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);          /* extern */
s32 func_0030F380(u8, s32, f32);                    /* extern */
void *func_00312390(s32, s32, s32);               /* extern */
s32 func_003167BC(s32);                             /* extern */

void *func_0030FF80(void *arg0) {
    s32 temp_s1;

    temp_s1 = func_0030F380(M2C_FIELD(arg0, u8 *, 0x50), M2C_FIELD(arg0, s32 *, 0x34), M2C_FIELD(arg0, f32 *, 0x4C));
    return func_00312390(M2C_FIELD(arg0, s32 *, 0x24), func_003167BC(M2C_FIELD(arg0, s32 *, 0x20)), temp_s1);
}
