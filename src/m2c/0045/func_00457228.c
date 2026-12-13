#include "common.h"
#include "m2c_macros.h"
void func_0010D13C(void *, void *, void *, s32, s32);
void func_0010D1AC();
void func_0010D6D4(void *, void *, void *, s32);
extern s32 D_006BA790;
extern s32 D_006BA870;
extern s32 D_006BB100;
extern s32 D_006BB110;
extern s32 D_006BB120;
extern s32 D_006BB130;
extern s32 D_006BB140;
extern s32 D_006BB150;
extern s32 D_006BB160;
extern s32 D_006BB170;
extern s32 D_006BB180;
extern s32 D_006BB190;
extern s32 D_006BB1A8;
extern s32 D_006BB1C0;
extern s32 D_006BB1D8;
extern s32 D_006BB1F0;
extern s32 D_006BB208;
extern s32 D_006BB220;
extern s32 D_006BB238;
extern s32 D_006BB250;
extern s32 D_006BB268;

void func_00457228(u8 *arg0)
{
    u8 *temp_s0;
    s32 var_s1;

    var_s1 = 0;
    do {
        temp_s0 = arg0 + (var_s1 * 0xE0);
        var_s1 += 1;
        func_0010D13C(temp_s0 + 0x1A0, arg0, &D_006BA790, 8, 0x8);
        func_0010D13C(temp_s0 + 0x520, arg0, &D_006BA870, 8, 0x8);
    } while (var_s1 < 4);
    func_0010D1AC(arg0 + 0x1A0, &D_006BB100);
    func_0010D1AC(arg0 + 0x280, &D_006BB110);
    func_0010D1AC(arg0 + 0x360, &D_006BB120);
    func_0010D1AC(arg0 + 0x440, &D_006BB130);
    func_0010D1AC(arg0 + 0x520, &D_006BB140);
    func_0010D1AC(arg0 + 0x600, &D_006BB150);
    func_0010D1AC(arg0 + 0x6E0, &D_006BB160);
    func_0010D1AC(arg0 + 0x7C0, &D_006BB170);
    func_0010D6D4(arg0 + 0x8A0, arg0, &D_006BB180, 0);
    func_0010D6D4(arg0 + 0x920, arg0, &D_006BB190, 0);
    func_0010D6D4(arg0 + 0x9A0, arg0, &D_006BB1A8, 0);
    func_0010D6D4(arg0 + 0xA20, arg0, &D_006BB1C0, 0);
    func_0010D6D4(arg0 + 0xAA0, arg0, &D_006BB1D8, 0);
    func_0010D6D4(arg0 + 0xB20, arg0, &D_006BB1F0, 0);
    func_0010D6D4(arg0 + 0xBA0, arg0, &D_006BB208, 0);
    func_0010D6D4(arg0 + 0xC20, arg0, &D_006BB220, 0);
    func_0010D6D4(arg0 + 0xCA0, arg0, &D_006BB238, 0);
    func_0010D6D4(arg0 + 0xD20, arg0, &D_006BB250, 0);
    func_0010D6D4(arg0 + 0xDA0, arg0, &D_006BB268, 0);
    M2C_FIELD(arg0, s8 *, 0x919) = 0;
    M2C_FIELD(arg0, s8 *, 0x999) = 0;
    M2C_FIELD(arg0, s8 *, 0xA19) = 0;
    M2C_FIELD(arg0, s8 *, 0xA99) = 0;
    M2C_FIELD(arg0, s8 *, 0xB19) = 0;
    M2C_FIELD(arg0, s8 *, 0xB99) = 0;
    M2C_FIELD(arg0, s8 *, 0xC19) = 0;
    M2C_FIELD(arg0, s8 *, 0xC99) = 0;
    M2C_FIELD(arg0, s8 *, 0xD19) = 0;
    M2C_FIELD(arg0, s8 *, 0xD99) = 0;
    M2C_FIELD(arg0, s8 *, 0xE19) = 0;
}
