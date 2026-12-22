#include "common.h"
#include "m2c_macros.h"

void func_0038D9CC(s32, s32);
void func_0038DAC8(s32, s32, u32);
void func_0038DBF8(s32, f32, u8);
s32 func_0038E4BC(s32, char *);
void func_0038EFC8(s32, f32);
void func_0038F028(s32, s32, f32);
void func_0038F5D4(s32, s32, f32);
extern s32 D_006354CC;
extern u8 D_006354D0;
extern char D_006E4038[];
extern char D_006E4040[];
extern char D_006E4048[];
extern char D_006E4058[];
extern char D_006E4070[];
extern char D_006E4078[];
extern char D_006E4080[];
extern char D_006E4088[];
extern char D_006E4090[];
extern char D_006E4098[];
extern char D_006E40A0[];
extern s32 D_0073B4E0;
extern s32 D_0073B4E4;
extern s32 D_0073B4E8;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 pad10[4];
    f32 unk20;
    f32 unk24;
    f32 unk28;
    f32 unk2C;
    s32 pad30;
    u8 unk34;
    u8 unk35;
    f32 unk38;
} Obj;

void func_004E442C(Obj *arg0) {
#ifndef VERSION_SCPS_15096
    s32 a;
    s32 b;
#endif

    if ((arg0->unk34 | arg0->unk35) != 0) {
        func_0038D9CC(arg0->unk0, 8);
        func_0038EFC8(arg0->unk0, arg0->unk20);
    }
    if ((arg0->unk34 ^ 1) & (arg0->unk35 ^ 1)) {
        func_0038D9CC(arg0->unk4, 8);
        func_0038EFC8(arg0->unk4, arg0->unk24);
    }
    func_0038D9CC(arg0->unk8, 8);
    func_0038EFC8(arg0->unk8, arg0->unk28);
    if ((D_0073B4E0 / 10) == 0) {
        func_0038DAC8(arg0->unk8, func_0038E4BC(arg0->unk8, D_006E4038), 0xC);
    } else {
        func_0038F5D4(arg0->unk8, func_0038E4BC(arg0->unk8, D_006E4038), (f32) (D_0073B4E0 / 10));
    }
    func_0038F5D4(arg0->unk8, func_0038E4BC(arg0->unk8, D_006E4040), (f32) (D_0073B4E0 % 10));
#ifndef VERSION_SCPS_15096
    a = D_006354CC == 2;
    b = D_006354CC == 3;
    if (a | b | D_006354D0) {
        if (D_0073B4E0 >= 2) {
            func_0038F5D4(arg0->unk0, func_0038E4BC(arg0->unk0, D_006E4048), 0.0f);
        } else {
            func_0038F5D4(arg0->unk0, func_0038E4BC(arg0->unk0, D_006E4048), 1.0f);
        }
        if (D_0073B4E0 >= 2) {
            func_0038F5D4(arg0->unk4, func_0038E4BC(arg0->unk4, D_006E4048), 0.0f);
        } else {
            func_0038F5D4(arg0->unk4, func_0038E4BC(arg0->unk4, D_006E4048), 1.0f);
        }
    }
#endif
    func_0038D9CC(arg0->unkC, 8);
    func_0038F028(arg0->unkC, func_0038E4BC(arg0->unkC, D_006E4058), arg0->unk2C);
    func_0038DAC8(arg0->unkC, func_0038E4BC(arg0->unkC, D_006E4070), 0xC);
    func_0038DAC8(arg0->unkC, func_0038E4BC(arg0->unkC, D_006E4078), 0xC);
    func_0038DAC8(arg0->unkC, func_0038E4BC(arg0->unkC, D_006E4080), 0xC);
    if ((D_0073B4E8 / 10) == 0) {
        func_0038DAC8(arg0->unkC, func_0038E4BC(arg0->unkC, D_006E4088), 0xC);
    } else {
        func_0038F5D4(arg0->unkC, func_0038E4BC(arg0->unkC, D_006E4088), (f32) (D_0073B4E8 / 10));
    }
    func_0038F5D4(arg0->unkC, func_0038E4BC(arg0->unkC, D_006E4090), (f32) (D_0073B4E8 % 10));
    if ((D_0073B4E4 / 10) == 0) {
        func_0038F5D4(arg0->unkC, func_0038E4BC(arg0->unkC, D_006E4098), (f32) (D_0073B4E4 % 10));
        func_0038DAC8(arg0->unkC, func_0038E4BC(arg0->unkC, D_006E40A0), 0xC);
    } else {
        func_0038F5D4(arg0->unkC, func_0038E4BC(arg0->unkC, D_006E4098), (f32) (D_0073B4E4 / 10));
        func_0038F5D4(arg0->unkC, func_0038E4BC(arg0->unkC, D_006E40A0), (f32) (D_0073B4E4 % 10));
    }
    if (arg0->unk34 != 0) {
        arg0->unk38 = arg0->unk38 * 1.086f;
        if (arg0->unk38 >= 1.0f) {
            arg0->unk38 = 1.0f;
        }
    } else if (arg0->unk35 != 0) {
        arg0->unk38 = arg0->unk38 * 0.913f;
        if (arg0->unk38 <= 0.0f) {
            arg0->unk38 = 0.0f;
        }
    }
    func_0038DBF8(arg0->unk8, arg0->unk38, 0);
    func_0038DBF8(arg0->unkC, arg0->unk38, 0);
}
