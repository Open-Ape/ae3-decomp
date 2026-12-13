#include "common.h"
#include "m2c_macros.h"

int func_0029157C(void);
void func_0035AB88(void *, void *);
s32 func_00362178(void *);
M2C_UNK func_0022235C(s32, M2C_UNK, M2C_UNK);       /* extern */
f32 func_0026FAA0(M2C_UNK *, f32);                  /* extern */
M2C_UNK func_00291708(s32, M2C_UNK, f32);           /* extern */
extern M2C_UNK D_00649910;
extern M2C_UNK D_006E4FB0;

void func_00222734(s32 arg0, f32 fparg0) {
    u8 sp[32];
    s32 temp_s0;

    temp_s0 = func_0029157C();
    func_00291708(temp_s0, 0, func_0026FAA0(&D_00649910, fparg0));
    func_0022235C(arg0, 0xB4, 0);
    func_0035AB88(sp, &D_006E4FB0);
    func_00362178(sp);
}
