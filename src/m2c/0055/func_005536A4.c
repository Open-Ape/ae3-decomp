#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001E9F78(s128 *);
M2C_UNK func_00255498(s32);
M2C_UNK func_00255838();
struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);
M2C_UNK Octaword_fromText(s128 *, s8 *);
M2C_UNK func_0036EE10();
extern s32 D_00649670;
extern s32 D_00693ED0;
extern M2C_UNK D_006A5AE8;
extern M2C_UNK D_006B08A8;
extern s8 D_00701270;

void func_005536A4(M2C_UNK **arg0) {
    u8 sp[0x20];
    *arg0 = &D_006B08A8;
    Octaword_fromText(sp, &D_00701270);
    func_001E9F78(sp);
    func_00255838();
    func_00255498(D_00649670);
    func_0036EE10();
    D_00693ED0 = 0;
    *arg0 = &D_006A5AE8;
}
