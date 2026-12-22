#include "common.h"
#include "m2c_macros.h"

s32 func_0029157C();                                /* extern */
M2C_UNK func_00291800(s32, f32);                    /* extern */
s32 (***func_0032161C())(M2C_UNK);                  /* extern */
extern f32 D_00649920;

void func_003241C0(void *arg0) {
    D_00649920 = M2C_FIELD(arg0, f32 *, 0x18);
    func_00291800(func_0029157C(), M2C_FIELD(arg0, f32 *, 0x18));
}
