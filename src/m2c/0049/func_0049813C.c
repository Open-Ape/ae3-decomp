#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00117C84();
M2C_UNK func_00126F24();
M2C_UNK func_00132930();
void func_00132988(void *, s32);
s32 (***func_0015DCDC(s32, s32))(M2C_UNK);
M2C_UNK func_00288798();
M2C_UNK func_0038CFD8();
M2C_UNK **func_0041B800();
M2C_UNK **func_00498A38();
extern s32 D_006318B8;
extern s32 D_006318D0;
extern M2C_UNK **D_006A5A98;

void func_0049813C(void) {
    M2C_UNK **temp_v0;

    if (D_006A5A98 == NULL) {
        temp_v0 = func_0041B800(0x14);
        func_00132930(temp_v0);
        D_006A5A98 = temp_v0;
    }
    func_00132988(D_006A5A98, 2);
    func_00117C84(D_006318B8);
    func_0038CFD8(func_00498A38(0));
    func_00126F24(D_006318D0);
    func_00288798();
}
