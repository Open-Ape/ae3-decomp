#include "common.h"
void func_0010CD14(void **);
s32 func_0010D13C();
void func_0010D1AC();
extern s32 D_006BB560;
extern s32 D_006BB808;
extern s32 D_006BB818;
extern s32 D_006BB828;
extern s32 D_006BB838;

void func_0045A504(u8 *arg0)
{
    u8 *temp_s0;
    s32 var_s1;
    void *temp_s0_2;

    var_s1 = 0;
    do {
        temp_s0 = arg0 + (var_s1 * 0xE0);
        var_s1 += 1;
        temp_s0_2 = temp_s0 + 0x130;
        func_0010D13C(temp_s0_2, arg0, &D_006BB560, 0, 128);
        func_0010CD14(temp_s0_2);
    } while (var_s1 < 4);
    func_0010D1AC(arg0 + 0x130, &D_006BB808);
    func_0010D1AC(arg0 + 0x210, &D_006BB818);
    func_0010D1AC(arg0 + 0x2F0, &D_006BB828);
    func_0010D1AC(arg0 + 0x3D0, &D_006BB838);
}
