#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0010105C(s32, M2C_UNK);                /* extern */
struct Name;
s32 func_0036EDAC(M2C_UNK, M2C_UNK *, M2C_UNK *);   /* extern */
s32 func_004357C0(M2C_UNK, M2C_UNK *, M2C_UNK);     /* extern */
extern s32 D_00696FC0;
extern s32 D_00696FC4;
extern s64 D_00696FD0;
extern s64 D_00696FD8;
extern M2C_UNK D_007091A0;
extern M2C_UNK D_007091D0;
extern M2C_UNK func_0031A3E8;

void func_0031A408(void) {
    s32 temp_v0;

    temp_v0 = func_0036EDAC(0x440, &D_007091D0, &D_007091A0);
    D_00696FC0 = temp_v0;
    func_0010105C(temp_v0, 0x40);
    D_00696FD8 = 0;
    D_00696FD0 = 0;
    D_00696FC4 = func_004357C0(3, &func_0031A3E8, -1);
}
