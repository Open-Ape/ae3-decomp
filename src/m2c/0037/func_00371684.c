#include "common.h"
void *_Znwj(u32);
#include "m2c_macros.h"
void func_0020AE70();
void func_005BA110(void *, int, int, f32);
extern s32 D_006B4150;
extern s32 D_006B4188;
extern s32 D_00715850;

void *func_00371684(void *arg0) {
    void *temp_v0;

    temp_v0 = _Znwj(0xA0);
    func_0020AE70(temp_v0, &D_00715850, 0xA0, arg0, 5);
    M2C_FIELD(temp_v0, s128 *, 0x60) = (s128) M2C_FIELD(arg0, s128 *, 0);
    M2C_FIELD(temp_v0, M2C_UNK **, 0) = &D_006B4150;
    M2C_FIELD(temp_v0, s128 *, 0x70) = (s128) M2C_FIELD(arg0, s128 *, 0x10);
    func_005BA110(temp_v0 + 0x80, 0, 9, 0.0f);
    M2C_FIELD(temp_v0, s8 *, 0x94) = 0;
    M2C_FIELD(temp_v0, M2C_UNK **, 0x80) = &D_006B4188;
    return temp_v0;
}
