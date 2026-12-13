#include "common.h"
#include "m2c_macros.h"

void func_0012613C(void *);
void func_0038D9CC(s32, s32);
void func_0038DAC8(s32, s32, u32);
s32 func_0038E4BC(s32, char *);
void func_0038EFC8(s32, f32);
void func_0038F5D4(s32, s32, f32);
extern char D_006C6108[];
extern char D_006C6118[];
extern char D_006C6128[];
extern char D_006C6138[];
extern char D_006C6148[];
extern char D_006C6158[];
extern char D_006C6168[];
extern char D_006C6178[];
extern char D_006C6188[];
extern char D_006C6198[];
extern char D_006C61A8[];

typedef struct {
    s32 unk0;
    s32 unk4;
    f32 unk8;
} Pad;
extern Pad D_006496F8;

typedef struct {
    f32 unk0;
    f32 unk4;
    s32 unk8;
    u32 unkC;
    u32 unk10;
    u32 unk14;
    f32 unk18;
    f32 unk1C;
} Obj;

static inline s32 PadHeld(Pad *pad, s32 mask) {
    return pad->unk0 & mask;
}

void func_00125124(Obj *arg0) {
    Pad *pad = &D_006496F8;

    if (!PadHeld(pad, 0x400) && !PadHeld(pad, 0x10) && !(pad->unk8 <= -0.4f)) {
        arg0->unk0 = 1.0f;
    }
    if (!PadHeld(pad, 0x2000) && !PadHeld(pad, 0x20) && !(pad->unk8 >= 0.4f)) {
        arg0->unk4 = 1.0f;
    }
    if (arg0->unk10 != 8) {
        func_0038D9CC(arg0->unk8, 8);
        func_0038EFC8(arg0->unk8, arg0->unk18);
        switch (arg0->unk10) {
        case 1:
            func_0038DAC8(arg0->unk8, func_0038E4BC(arg0->unk8, D_006C6108), 8);
            func_0038DAC8(arg0->unk8, func_0038E4BC(arg0->unk8, D_006C6118), 8);
            func_0038DAC8(arg0->unk8, func_0038E4BC(arg0->unk8, D_006C6128), 8);
            func_0038DAC8(arg0->unk8, func_0038E4BC(arg0->unk8, D_006C6138), 8);
        case 0:
            func_0038DAC8(arg0->unk8, func_0038E4BC(arg0->unk8, D_006C6148), 8);
            func_0038DAC8(arg0->unk8, func_0038E4BC(arg0->unk8, D_006C6158), 8);
            func_0038DAC8(arg0->unk8, func_0038E4BC(arg0->unk8, D_006C6168), 8);
            break;
        case 2:
            func_0038DAC8(arg0->unk8, func_0038E4BC(arg0->unk8, D_006C6178), 8);
            func_0038DAC8(arg0->unk8, func_0038E4BC(arg0->unk8, D_006C6188), 8);
            func_0038DAC8(arg0->unk8, func_0038E4BC(arg0->unk8, D_006C6198), 8);
            func_0038DAC8(arg0->unk8, func_0038E4BC(arg0->unk8, D_006C61A8), 8);
            func_0038DAC8(arg0->unk8, func_0038E4BC(arg0->unk8, D_006C6148), 8);
            func_0038DAC8(arg0->unk8, func_0038E4BC(arg0->unk8, D_006C6158), 8);
            func_0038DAC8(arg0->unk8, func_0038E4BC(arg0->unk8, D_006C6168), 8);
            break;
        case 3:
            func_0038DAC8(arg0->unk8, func_0038E4BC(arg0->unk8, D_006C6108), 8);
            func_0038DAC8(arg0->unk8, func_0038E4BC(arg0->unk8, D_006C6118), 8);
            func_0038DAC8(arg0->unk8, func_0038E4BC(arg0->unk8, D_006C6128), 8);
            func_0038DAC8(arg0->unk8, func_0038E4BC(arg0->unk8, D_006C6138), 8);
            func_0038DAC8(arg0->unk8, func_0038E4BC(arg0->unk8, D_006C6178), 8);
            func_0038DAC8(arg0->unk8, func_0038E4BC(arg0->unk8, D_006C6188), 8);
            func_0038DAC8(arg0->unk8, func_0038E4BC(arg0->unk8, D_006C6198), 8);
            func_0038DAC8(arg0->unk8, func_0038E4BC(arg0->unk8, D_006C61A8), 8);
            func_0038F5D4(arg0->unk8, func_0038E4BC(arg0->unk8, D_006C6148), 0.0f);
            func_0038F5D4(arg0->unk8, func_0038E4BC(arg0->unk8, D_006C6168), 0.0f);
            break;
        case 4:
            func_0038F5D4(arg0->unk8, func_0038E4BC(arg0->unk8, D_006C6148), 0.0f);
            func_0038F5D4(arg0->unk8, func_0038E4BC(arg0->unk8, D_006C6168), 0.0f);
            break;
        case 5:
            func_0038F5D4(arg0->unk8, func_0038E4BC(arg0->unk8, D_006C6148), 0.0f);
            func_0038F5D4(arg0->unk8, func_0038E4BC(arg0->unk8, D_006C6168), 1.0f);
            break;
        case 6:
            func_0038F5D4(arg0->unk8, func_0038E4BC(arg0->unk8, D_006C6148), 0.0f);
            func_0038F5D4(arg0->unk8, func_0038E4BC(arg0->unk8, D_006C6168), 0.0f);
            func_0038DAC8(arg0->unk8, func_0038E4BC(arg0->unk8, D_006C6108), 8);
            func_0038DAC8(arg0->unk8, func_0038E4BC(arg0->unk8, D_006C6118), 8);
            func_0038DAC8(arg0->unk8, func_0038E4BC(arg0->unk8, D_006C6128), 8);
            func_0038DAC8(arg0->unk8, func_0038E4BC(arg0->unk8, D_006C6138), 8);
            break;
        case 7:
            func_0038F5D4(arg0->unk8, func_0038E4BC(arg0->unk8, D_006C6148), 1.0f);
            func_0038F5D4(arg0->unk8, func_0038E4BC(arg0->unk8, D_006C6168), 1.0f);
            break;
        }
    }
    switch (arg0->unkC) {
    case 0:
    case 2:
    case 4:
        if (arg0->unk10 != arg0->unk14) {
            arg0->unkC = 3;
        }
        break;
    case 1:
        if (arg0->unk1C <= arg0->unk18) {
            arg0->unk18 = arg0->unk1C;
        } else {
            arg0->unk18 = arg0->unk18 + 4.0f;
        }
        if (arg0->unk1C <= arg0->unk18) {
            if (arg0->unk10 == arg0->unk14) {
                arg0->unkC = 2;
            } else {
                arg0->unkC = 3;
            }
        }
        break;
    case 3:
        if (arg0->unk18 <= 0.0f) {
            arg0->unk18 = 0.0f;
        } else {
            arg0->unk18 = arg0->unk18 - 5.0f;
        }
        if (arg0->unk18 <= 0.0f) {
            if (arg0->unk14 != 8) {
                arg0->unkC = 1;
            }
            arg0->unk10 = arg0->unk14;
        }
        break;
    }
    func_0012613C(arg0);
}
