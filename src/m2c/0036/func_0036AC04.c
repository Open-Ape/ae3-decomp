#include "common.h"
s32 *func_0015DA88(void);
void func_0015DAD0();
void func_0015DAD8();
void func_0015DAE0();
void func_0015DAE8();
unsigned long func_003B11D0(s32, s32, s32, s32, f32);
void func_00400528(s32, s8 *);
void func_00400530(s32, s8 *);
void func_00400700(s8 *);
extern s32 D_007152B0;
extern s32 D_007152D8;
extern s32 D_007152E8;
extern s32 D_007152F8;
extern s32 D_00715300;
extern s32 D_00715308;
extern s32 D_00715348;

void func_0036AC04(void)
{
    s8 channel0[32], channel1[32], voice0[32], voice1[32], status[256];
    s64 rgba;

    func_00400528(0, channel0);
    func_00400528(1, channel1);
    func_00400530(0, voice0);
    func_00400530(1, voice1);
    func_00400700(status);
    func_0015DAE0(func_0015DA88(), -0xE);
    rgba = func_003B11D0(0xFF, 0xFF, 0xFF, 0x80, 1.0f) << 0x20;
    func_0015DAD0(func_0015DA88(), rgba >> 0x20);
    func_0015DAD8(func_0015DA88(), 0x1E, 0x64);
    func_0015DAE8(func_0015DA88(), &D_007152B0);
    func_0015DAE8(func_0015DA88(), &D_007152D8, channel0);
    func_0015DAE8(func_0015DA88(), &D_007152E8, channel1);
    func_0015DAE8(func_0015DA88(), &D_007152F8, voice0);
    func_0015DAE8(func_0015DA88(), &D_00715300, voice1);
    func_0015DAE8(func_0015DA88(), &D_00715308);
    func_0015DAE8(func_0015DA88(), &D_00715348, status);
}
