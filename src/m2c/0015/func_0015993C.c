#include "common.h"

typedef struct {
    u8 pad0[0x28];
    s32 unk28;
    s32 unk2C;
    u8 pad30[0x14];
    s32 unk44;
    s32 unk48;
} Ctx;

extern Ctx *D_00649434;
extern s32 D_00635544;
extern u8 D_006354E0;
extern u8 D_006354E1;
extern u8 D_006354E2;
extern s8 D_0072C6C8;
extern u8 D_0072C6E0[];
extern u8 D_006CCA00[];
extern u8 D_006CCA08[];

s32 func_00359164(void);
s32 func_003703D4(void);
s32 func_0024B818(void *, u32);
void func_001595D0(void);
s32 func_0015BDE0(void);
s32 func_0015BA28(s32);
s32 func_0015BA40(s32, s32);
s32 func_0015C1E8(void);
s32 func_0015C024(s32);
s32 func_0015C10C(s32, s32);
s32 func_0024B838(s32);
s32 func_0015DA88(void);
s32 func_0015DB18(s32, s32);
s32 func_002478EC(void *);
s32 func_00248728(void *, s32);
s32 func_0024590C(s32);

void func_0015993C(void) {
    s32 x1, x2, x3, x4;
    s32 b;

    func_00359164();
    if (func_003703D4()) {
        D_00635544 = 4;
    }
    func_0024B818(D_006CCA00, 0x800000FF);
    func_001595D0();
    func_0015BA28(func_0015BDE0());
    x1 = D_00649434->unk44;
    func_0015BA40(func_0015BDE0(), x1);
    func_0015C024(func_0015C1E8());
    x2 = D_00649434->unk44;
    func_0015C10C(func_0015C1E8(), x2);
    b = 0;
    if (D_006354E2 || D_006354E1) {
        b = !D_006354E0;
    }
    if ((u8)b) {
        func_0024B838(D_00649434->unk44);
    }
    x3 = D_00649434->unk48;
    func_0015DB18(func_0015DA88(), x3);
    x4 = D_00649434->unk2C;
    if (D_0072C6C8 == 0) {
        func_002478EC(D_0072C6E0);
        *(volatile s8 *)&D_0072C6C8 = 1;
    }
    func_00248728(D_0072C6E0, x4);
    func_0024590C(D_00649434->unk28);
    func_0024B818(D_006CCA08, 0x8000FF00);
}
