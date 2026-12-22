#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_004A04A0(void *);                      /* extern */
M2C_UNK func_004A052C(void *, M2C_UNK);             /* extern */

void func_005B4C60(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0) = 0;
    M2C_FIELD(arg0, s32 *, 4) = 0;
    func_004A04A0(arg0 + 8);
    func_004A04A0(arg0 + 0x18);
    func_004A052C(arg0, 0);
}
