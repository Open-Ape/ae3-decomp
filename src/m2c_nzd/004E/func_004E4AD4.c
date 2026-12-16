#include "common.h"

void func_0038D9CC(s32, s32);
void func_0038DAC8(s32, s32, u32);
void func_0038DBF8(s32, f32, u8);
s32 func_0038E4BC(s32, char *);
void func_0038EFC8(s32, f32);
void func_0038F028(s32, s32, f32);
void func_0038F5D4(s32, s32, f32);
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

typedef struct { s128 a, b; } Name;
extern Name D_006E4110;
extern char D_006E4130[];
s32 *func_002716BC(void);
Name *func_003714A0(Name *out, s32 *obj, void *key);
int strcmp(const char *, const char *);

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
    u8 unk30;
    u8 unk31;
    f32 unk34;
} Obj;

void func_004E4AD4(Obj *arg0) {
    Name copy, result, key;

    if ((arg0->unk30 | arg0->unk31) != 0) {
        func_0038D9CC(arg0->unk0, 8);
        func_0038EFC8(arg0->unk0, arg0->unk20);
    }
    if ((arg0->unk30 ^ 1) & (arg0->unk31 ^ 1)) {
        func_0038D9CC(arg0->unk4, 8);
        func_0038EFC8(arg0->unk4, arg0->unk24);
    }
    if (D_0073B4E0 == 0) {
        s32 *obj = func_002716BC();
        key = D_006E4110;
        func_003714A0(&result, obj, &key);
        copy = result;
        if (strcmp((const char *)&copy, D_006E4130) == 0) {
            func_0038D9CC(arg0->unk8, 8);
            func_0038EFC8(arg0->unk8, arg0->unk28);
        }
    }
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
    if (arg0->unk30 != 0) {
        arg0->unk34 = arg0->unk34 * 1.086f;
        if (arg0->unk34 >= 1.0f) {
            arg0->unk34 = 1.0f;
        }
    } else if (arg0->unk31 != 0) {
        arg0->unk34 = arg0->unk34 * 0.913f;
        if (arg0->unk34 <= 0.0f) {
            arg0->unk34 = 0.0f;
        }
    }
    func_0038DBF8(arg0->unk8, arg0->unk34, 0);
    func_0038DBF8(arg0->unkC, arg0->unk34, 0);
}
