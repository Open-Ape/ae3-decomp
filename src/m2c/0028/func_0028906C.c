#include "common.h"
#include "m2c_macros.h"

void func_0020B8F0(s32);
void *_Znwj(u32);
void func_0020B498(M2C_UNK **, s32);
extern M2C_UNK D_006AF900;

M2C_UNK **func_0028906C(s32 arg0) {
    M2C_UNK **temp_v0;

    temp_v0 = _Znwj(0xA0);
    func_0020B498(temp_v0, arg0);
    *temp_v0 = &D_006AF900;
    func_0020B8F0((s32) temp_v0);
    return temp_v0;
}
