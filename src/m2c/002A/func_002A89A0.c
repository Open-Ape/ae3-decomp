#include "common.h"
#include "m2c_macros.h"

s32 func_0038E4BC(s32);                             /* extern */
M2C_UNK func_0038F5D4(s32, s32, f32);               /* extern */

void func_002A89A0(void *arg0, f32 fparg0) {
    func_0038F5D4(M2C_FIELD(arg0, s32 *, 0x88), func_0038E4BC(M2C_FIELD(arg0, s32 *, 0x88)), fparg0);
    M2C_FIELD(arg0, s8 *, 0x23) = 0;
}
