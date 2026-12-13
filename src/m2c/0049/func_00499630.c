#include "common.h"
#include "m2c_macros.h"

s32 func_0012FF24(s32, s32);
void func_0038D9CC(s32, s32);
void func_0038DAC8(s32, s32, u32);
void func_0038EC34(s32, s32, f32, f32);
void func_0038F028(s32, s32, f32);
void func_0038F180(s32, s32, f32);
void func_0038F440(s32, s32, f32);
void func_0038F5D4(s32, s32, f32);
void func_0038F8EC(s32, s32, f32, f32, f32);
extern s32 D_006A5AAC;
extern s32 D_006A5BA8[];

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    s32 unk30;
    s32 unk34;
    s32 unk38;
    s32 pad3C[6];
    s32 unk54;
    s32 unk58;
    s32 unk5C;
} Obj;

void func_00499630(Obj *arg0, f32 fparg0) {
    s32 v;
    f32 x;

    func_0038D9CC(arg0->unk0, 8);
    if (arg0->unk54 == 0) {
        if (arg0->unk30 == 0) {
            func_0038F5D4(arg0->unk0, arg0->unk4, 1.0f);
            func_0038F5D4(arg0->unk0, arg0->unk8, 0.0f);
            func_0038F180(arg0->unk0, arg0->unk18, 0.0f);
        } else {
            func_0038F5D4(arg0->unk0, arg0->unk4, 0.0f);
            func_0038F5D4(arg0->unk0, arg0->unk8, 1.0f);
            func_0038F180(arg0->unk0, arg0->unk18, 1.0f);
        }
        func_0038F440(arg0->unk0, arg0->unk24, 0.0f);
        func_0038F440(arg0->unk0, arg0->unk28, 0.0f);
        func_0038F180(arg0->unk0, arg0->unkC, (f32) arg0->unk34);
        func_0038F8EC(arg0->unk0, arg0->unk10, (f32) arg0->unk34, 1.0f, 1.0f);
        if (arg0->unk34 < 5) {
            arg0->unk34 = 0;
        } else {
            arg0->unk34 = arg0->unk34 - 4;
        }
        func_0038F028(arg0->unk0, arg0->unk2C, 0.0f);
        func_0038DAC8(arg0->unk0, arg0->unk1C, 8);
        func_0038DAC8(arg0->unk0, arg0->unk20, 8);
    } else {
        func_0038F180(arg0->unk0, arg0->unkC, (f32) arg0->unk34);
        func_0038F8EC(arg0->unk0, arg0->unk10, (f32) arg0->unk34, 1.0f, 1.0f);
        if (arg0->unk34 >= 0x1A) {
            arg0->unk34 = 0x1E;
        } else {
            arg0->unk34 = arg0->unk34 + 4;
        }
        func_0038F5D4(arg0->unk0, arg0->unk4, 0.0f);
        func_0038F5D4(arg0->unk0, arg0->unk8, (f32) D_006A5BA8[arg0->unk58]);
        if (arg0->unk58 == 1) {
            func_0038F440(arg0->unk0, arg0->unk24, 0.0f);
        } else {
            func_0038F440(arg0->unk0, arg0->unk24, 1.0f);
        }
        if (arg0->unk58 == 5) {
            func_0038F440(arg0->unk0, arg0->unk28, 0.0f);
        } else {
            func_0038F440(arg0->unk0, arg0->unk28, 1.0f);
        }
        func_0038F8EC(arg0->unk0, arg0->unk24, (f32) arg0->unk38, 1.0f, 1.0f);
        func_0038F8EC(arg0->unk0, arg0->unk28, (f32) arg0->unk38, 1.0f, 1.0f);
        if (arg0->unk38 >= 0x17) {
            arg0->unk38 = 1;
        } else {
            arg0->unk38 = arg0->unk38 + 1;
        }
        if (arg0->unk58 == 1) {
            func_0038DAC8(arg0->unk0, arg0->unk1C, 8);
        }
        v = func_0012FF24(D_006A5AAC, 0x14) ? 7 : 6;
        if (v == arg0->unk58) {
            func_0038DAC8(arg0->unk0, arg0->unk20, 8);
        }
        func_0038F028(arg0->unk0, arg0->unk2C, 1.0f);
        x = fparg0 * -0.5f;
        func_0038EC34(arg0->unk0, arg0->unk2C, x, ((f32) arg0->unk5C * 0.062499996f) + -0.12f);
    }
    x = fparg0 * -0.5f;
    func_0038EC34(arg0->unk0, arg0->unkC, x, 0.0f);
    func_0038EC34(arg0->unk0, arg0->unk10, x, 0.0f);
    func_0038EC34(arg0->unk0, arg0->unk14, x, 0.0f);
    func_0038EC34(arg0->unk0, arg0->unk4, x, 0.0f);
    func_0038EC34(arg0->unk0, arg0->unk8, x, 0.0f);
    func_0038EC34(arg0->unk0, arg0->unk18, x, 0.0f);
    func_0038EC34(arg0->unk0, arg0->unk24, x, 0.0f);
    func_0038EC34(arg0->unk0, arg0->unk28, x, 0.0f);
    func_0038EC34(arg0->unk0, arg0->unk1C, x, 0.0f);
    func_0038EC34(arg0->unk0, arg0->unk20, x, 0.0f);
}
