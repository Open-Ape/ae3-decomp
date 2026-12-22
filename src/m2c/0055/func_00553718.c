#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001E9F78();                      /* extern */
M2C_UNK func_00255498();                         /* extern */
M2C_UNK func_00255838();                            /* extern */
M2C_UNK func_0035AB88();           /* extern */
M2C_UNK func_0036EE10();                            /* extern */
M2C_UNK func_0041A3B0();                  /* extern */
extern s32 D_00649670;
extern s32 D_00693ED0;
extern M2C_UNK D_006A5AE8;
extern M2C_UNK D_006B08A8;
extern M2C_UNK D_00701270;

void func_00553718(M2C_UNK **arg0) {
    u8 sp[0x20];
    *arg0 = &D_006B08A8;
    func_0035AB88(sp, &D_00701270);
    func_001E9F78(sp);
    func_00255838();
    func_00255498(D_00649670);
    func_0036EE10();
    D_00693ED0 = 0;
    *arg0 = &D_006A5AE8;
    func_0041A3B0(arg0);
}
