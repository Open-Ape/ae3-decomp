#include "common.h"
#include "m2c_macros.h"
void _ZdlPv(void *);
s32 func_00344EA4(s32, f32);
void func_00351358();
extern s32 D_006B1BC0;
extern s32 D_006B3470;

void func_005AA3D0(void *arg0) {
    int handle = M2C_FIELD(arg0, s32 *, 0x20);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B3470;
    func_00344EA4(handle, 1.5f);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B1BC0;
    func_00351358(arg0);
    _ZdlPv(arg0);
}
