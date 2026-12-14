#include "common.h"
#include "m2c_macros.h"
void _ZdlPv(void *);
void func_001E8380();
s32 func_00252B3C();
s32 func_00252B8C();
s32 func_00252C18();
s32 func_00252C88();
void **func_00252E1C();
void func_0025C26C();
void func_0026CCF0(f32);
void func_0026DD4C();
void func_0026DDC8();
void func_0026DF68();
void ***func_00281870();
void func_002819B0();
void func_00288530();
void func_002B4490();
s32 func_00319968();
void func_005330CC();
void func_0053395C();
void func_00533D78();
void func_00534CE4();
extern s32 D_006F2770;
extern s32 D_006F2798;
extern s32 D_006F27B8;
extern s32 D_006F27C8;
extern s32 D_0073FE20;

void func_005328B8(void *arg0)
{
    u8 sp[0x10];
    s32 **temp_s0_2;
    void **temp_v0;
    void *temp_s0;

    temp_s0 = arg0 + 0x70;
    if (M2C_FIELD(arg0, u8 *, 0xC) != 0) {
        func_00534CE4(arg0 + 0x2E0);
        func_00533D78(arg0 + 0x140);
        if (M2C_FIELD(arg0, u8 *, 0x10C) != 0) {
            func_0053395C(temp_s0);
            func_002B4490(temp_s0);
            func_00319968(arg0 + 0xD4);
            func_00319968(arg0 + 0xEC);
            M2C_FIELD(arg0, u8 *, 0x10C) = 0U;
        }
        func_005330CC(arg0 + 0x20);
        func_00288530(0x1E);
        func_00288530(0x1D);
        temp_v0 = func_00252E1C();
        func_00252C88(temp_v0, M2C_FIELD(arg0, s32 *, 0x10));
        func_0026DD4C(sp, func_00252B3C(temp_v0, &D_006F2770, func_00252C18(temp_v0), 0));
        func_0026DF68(sp);
        func_0026DDC8(sp);
        func_00252B8C(temp_v0, &D_006F2798);
        func_001E8380(&D_006F27B8);
        func_00252B8C(temp_v0, &D_006F27C8);
        temp_s0_2 = M2C_FIELD(arg0, s32 ***, 0x1C);
        if (temp_s0_2 != NULL) {
            func_0025C26C(temp_s0_2);
            _ZdlPv(temp_s0_2);
        }
        func_002819B0(func_00281870(), &D_0073FE20);
        M2C_FIELD(arg0, u8 *, 0xC) = 0U;
        func_0026CCF0(0.5f);
    }
}
