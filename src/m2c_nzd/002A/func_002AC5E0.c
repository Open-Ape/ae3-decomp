#include "common.h"
#include "m2c_macros.h"

f32 func_002ABCB4(s32);
void func_0038D9CC(s32, s32);
void func_0038DAC8(s32, s32, u32);
void func_0038DBF8(s32, f32, u8);
void func_0038DC78(s32, s32, s32, f32);
void func_0038EC34(s32, s32, f32, f32);
void func_0038F10C(s32, f32);
void func_0038F5D4(s32, s32, f32);
void func_0038F998(s32, s32, f32, f32);
extern s32 D_006A3318;

typedef struct {
    s32 unk0;
    u8 unk4;
    u8 unk5;
    u8 pad6[6];
    u8 unkC;
    u8 unkD;
    u8 unkE;
    u8 unkF;
    f32 unk10;
    f32 unk14;
    f32 unk18;
    f32 unk1C;
    f32 unk20;
    f32 unk24;
    f32 unk28;
    f32 unk2C;
    f32 unk30;
    f32 unk34;
    f32 unk38;
    f32 unk3C;
    s32 unk40;
    s32 unk44;
    s8 unk48;
    s8 unk49;
    s8 unk4A;
    s8 unk4B;
    s8 unk4C;
    s8 unk4D;
} Obj;

void func_002AC5E0(Obj *arg0) {
    u8 d[4];
    f32 sign;
    s32 v;

    if (arg0->unk44 >= 9999) {
        d[3] = 9;
        d[2] = 9;
        d[1] = 9;
        d[0] = 9;
    } else {
        d[0] = arg0->unk44 / 1000;
        d[3] = arg0->unk44 % 10;
        d[1] = (arg0->unk44 % 1000) / 100;
        d[2] = ((arg0->unk44 % 1000) % 100) / 10;
    }
    v = d[0];
    if (arg0->unkC != v && arg0->unk28 <= 0.2f) {
        arg0->unk28 = 1.0f;
    }
    arg0->unkC = v;
    v = d[1];
    if (arg0->unkD != v && arg0->unk2C <= 0.2f) {
        arg0->unk2C = 1.0f;
    }
    arg0->unkD = v;
    v = d[2];
    if (arg0->unkE != v && arg0->unk30 <= 0.2f) {
        arg0->unk30 = 1.0f;
    }
    arg0->unkE = v;
    v = d[3];
    if (arg0->unkF != v && arg0->unk34 <= 0.2f) {
        arg0->unk34 = 1.0f;
    }
    arg0->unkF = v;
    sign = 1.0f;
    func_0038D9CC(arg0->unk0, 8);
    func_0038F10C(arg0->unk0, arg0->unk3C);
    if (arg0->unk5 == 0) {
        sign = -1.0f;
    }
    if (arg0->unk44 >= 1000) {
        func_0038DC78(arg0->unk0, arg0->unk4A, 0, 1.0f);
        if (arg0->unk44 < 100) {
            func_0038DC78(arg0->unk0, arg0->unk4B, 0, 0.5f);
        } else {
            func_0038DC78(arg0->unk0, arg0->unk4B, 0, 1.0f);
        }
        if (arg0->unk44 < 10) {
            func_0038DC78(arg0->unk0, arg0->unk4C, 0, 0.5f);
        } else {
            func_0038DC78(arg0->unk0, arg0->unk4C, 0, 1.0f);
        }
        func_0038F5D4(arg0->unk0, arg0->unk4A, (f32) (s8) arg0->unkC);
        func_0038F5D4(arg0->unk0, arg0->unk4B, (f32) (s8) arg0->unkD);
        func_0038F5D4(arg0->unk0, arg0->unk4C, (f32) (s8) arg0->unkE);
        func_0038F5D4(arg0->unk0, arg0->unk4D, (f32) (s8) arg0->unkF);
        func_0038EC34(arg0->unk0, arg0->unk4A, 0.0f, arg0->unk18 - arg0->unk28 * sign * 0.03f);
        func_0038EC34(arg0->unk0, arg0->unk4B, 0.0f, arg0->unk1C - arg0->unk2C * sign * 0.03f);
        func_0038EC34(arg0->unk0, arg0->unk4C, 0.0f, arg0->unk20 - arg0->unk30 * sign * 0.03f);
        func_0038EC34(arg0->unk0, arg0->unk4D, 0.0f, arg0->unk20 - arg0->unk34 * sign * 0.03f);
        func_0038F998(arg0->unk0, arg0->unk4A, 1.0f, arg0->unk28 * sign * 0.4f + 1.0f);
        func_0038F998(arg0->unk0, arg0->unk4B, 1.0f, arg0->unk2C * sign * 0.4f + 1.0f);
        func_0038F998(arg0->unk0, arg0->unk4C, 1.0f, arg0->unk30 * sign * 0.4f + 1.0f);
        func_0038F998(arg0->unk0, arg0->unk4D, 1.0f, arg0->unk34 * sign * 0.4f + 1.0f);
    } else {
        if (arg0->unk44 < 100) {
            func_0038DC78(arg0->unk0, arg0->unk4A, 0, 0.5f);
        } else {
            func_0038DC78(arg0->unk0, arg0->unk4A, 0, 1.0f);
        }
        if (arg0->unk44 < 10) {
            func_0038DC78(arg0->unk0, arg0->unk4B, 0, 0.5f);
        } else {
            func_0038DC78(arg0->unk0, arg0->unk4B, 0, 1.0f);
        }
        func_0038F5D4(arg0->unk0, arg0->unk4A, (f32) (s8) arg0->unkD);
        func_0038F5D4(arg0->unk0, arg0->unk4B, (f32) (s8) arg0->unkE);
        func_0038F5D4(arg0->unk0, arg0->unk4C, (f32) (s8) arg0->unkF);
        func_0038EC34(arg0->unk0, arg0->unk4A, 0.0f, arg0->unk18 - arg0->unk2C * sign * 0.03f);
        func_0038EC34(arg0->unk0, arg0->unk4B, 0.0f, arg0->unk1C - arg0->unk30 * sign * 0.03f);
        func_0038EC34(arg0->unk0, arg0->unk4C, 0.0f, arg0->unk20 - arg0->unk34 * sign * 0.03f);
        func_0038F998(arg0->unk0, arg0->unk4A, 1.0f, arg0->unk2C * sign * 0.4f + 1.0f);
        func_0038F998(arg0->unk0, arg0->unk4B, 1.0f, arg0->unk30 * sign * 0.4f + 1.0f);
        func_0038F998(arg0->unk0, arg0->unk4C, 1.0f, arg0->unk34 * sign * 0.4f + 1.0f);
        func_0038DAC8(arg0->unk0, arg0->unk4D, 0xC);
    }
    func_0038EC34(arg0->unk0, arg0->unk48, 0.0f, arg0->unk10);
    func_0038EC34(arg0->unk0, arg0->unk49, 0.0f, arg0->unk14);
    func_0038DBF8(arg0->unk0, func_002ABCB4(D_006A3318), 0);
}
