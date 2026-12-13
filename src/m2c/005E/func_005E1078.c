#include "common.h"
#include "m2c_macros.h"

void func_0035AB88(void *, void *);
void func_00378100(void *, void *);
void func_0037A6DC(void *, f32);
extern M2C_UNK D_006B5420;
extern M2C_UNK D_00718C68;

void func_005E1078(void *arg0) {
    u8 sp[32];
    func_0035AB88(sp, &D_00718C68);
    func_00378100(arg0, sp);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B5420;
    func_0037A6DC(arg0 + 0x40, 0.0f);
    func_0037A6DC(arg0 + 0x4C, 0.0f);
    func_0037A6DC(arg0 + 0x50, 0.0f);
    M2C_FIELD(arg0, s32 *, 0x5C) = 0;
    M2C_FIELD(arg0, s32 *, 0x44) = 0;
    M2C_FIELD(arg0, s8 *, 0x48) = 0;
    M2C_FIELD(arg0, s32 *, 0x58) = 0;
    M2C_FIELD(arg0, s32 *, 0x54) = 1;
}
