#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001E8380(M2C_UNK *);                   /* extern */
M2C_UNK func_00252B8C(s32, M2C_UNK *);              /* extern */
s32 func_00252E1C();                                /* extern */
M2C_UNK func_0025C26C(s32);                         /* extern */
M2C_UNK func_0041A3B0(s32);                         /* extern */
extern s32 D_0064968C;
extern M2C_UNK D_006C51C0;
extern M2C_UNK D_006C5248;
extern M2C_UNK D_006C5268;

void func_00118C04(void) {
    s32 temp_s0;
    s32 temp_v0;

    func_001E8380(&D_006C51C0);
    temp_s0 = D_0064968C;
    if (temp_s0 != 0) {
        func_0025C26C(temp_s0);
        func_0041A3B0(temp_s0);
    }
    D_0064968C = 0;
    temp_v0 = func_00252E1C();
    func_00252B8C(temp_v0, &D_006C5248);
    func_00252B8C(temp_v0, &D_006C5268);
}
