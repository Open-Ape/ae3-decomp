#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0011591C();                         /* extern */
M2C_UNK func_00117C34();                         /* extern */
M2C_UNK func_00126D90();                         /* extern */
M2C_UNK func_00132930();                  /* extern */
M2C_UNK func_00132988();         /* extern */
s32 (***func_0015DCDC(s32, s32))(M2C_UNK);          /* extern */
M2C_UNK func_0038CFD0();                  /* extern */
M2C_UNK **func_0041B800();                   /* extern */
M2C_UNK **func_00498A38();                  /* static */
extern s32 D_006318B4;
extern s32 D_006318B8;
extern s32 D_006318D0;
extern M2C_UNK **D_006A5A98;

void func_004980B4(void) {
    M2C_UNK **temp_v0;

    if (D_006A5A98 == NULL) {
        temp_v0 = func_0041B800(0x14);
        func_00132930(temp_v0);
        D_006A5A98 = temp_v0;
    }
    func_00132988(D_006A5A98, 1);
    func_0011591C(D_006318B4);
    func_00117C34(D_006318B8);
    func_0038CFD0(func_00498A38(0));
    func_00126D90(D_006318D0);
}
