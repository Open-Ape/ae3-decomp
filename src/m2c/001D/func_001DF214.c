#include "common.h"
#include "m2c_macros.h"

s32 func_0028A31C();                                /* extern */
s32 *func_0028A4DC(s32, s32);                       /* extern */
s32 func_0028A508(s32, M2C_UNK *);                  /* extern */
extern M2C_UNK D_006DB498;

void func_001DF214(void **arg0) {
    void *temp_s1;

    temp_s1 = *arg0;
    M2C_FIELD(temp_s1, s32 *, 0x141C) = func_0028A508(func_0028A31C(), &D_006DB498);
    func_001DF1A4(func_0028A4DC(func_0028A31C(), M2C_FIELD(*arg0, s32 *, 0x141C)));
}
