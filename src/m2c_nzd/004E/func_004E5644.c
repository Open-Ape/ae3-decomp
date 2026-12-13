#include "common.h"
#include "m2c_macros.h"

void func_0038D9CC(s32, s32);
void func_0038DAC8(s32, s32, u32);
void func_0038DBF8(s32, f32, u8);
void func_0038DC78(s32, s32, s32, f32);
s32 func_0038E4BC(s32, char *);
void func_0038EFC8(s32, f32);
void func_0038F5D4(s32, s32, f32);
extern char D_006E4198[];
extern char D_006E41A8[];
extern char D_006E41B8[];
extern char D_006E41C8[];
extern char D_006E41D8[];
extern char D_006E41E8[];
extern char D_006E41F8[];
extern char D_006E4200[];
extern char D_006E4208[];
extern char D_006E4210[];
extern char D_006E4218[];
extern char D_006E4220[];
extern char D_006E4228[];
extern s32 D_0073B4EC;
extern s32 D_0073B4F0;
extern s32 D_0073B4F4;
extern s32 D_0073B4F8;

typedef struct {
    s32 unk0;
    s32 pad4[2];
    f32 unkC;
    u8 unk10;
    u8 unk11;
    f32 unk14;
} Obj;

void func_004E5644(Obj *arg0) {

    func_0038D9CC(arg0->unk0, 8);
    func_0038EFC8(arg0->unk0, arg0->unkC);
    if (D_0073B4F0 < 3) {
        func_0038F5D4(arg0->unk0, func_0038E4BC(arg0->unk0, D_006E4198), (f32) D_0073B4F0);
        func_0038F5D4(arg0->unk0, func_0038E4BC(arg0->unk0, D_006E41A8), (f32) ((D_0073B4EC % 100) / 10));
        func_0038F5D4(arg0->unk0, func_0038E4BC(arg0->unk0, D_006E41B8), (f32) (((D_0073B4EC / 100) % 60) % 10));
        func_0038F5D4(arg0->unk0, func_0038E4BC(arg0->unk0, D_006E41C8), (f32) (((D_0073B4EC / 100) % 60) / 10));
        func_0038F5D4(arg0->unk0, func_0038E4BC(arg0->unk0, D_006E41D8), (f32) (((D_0073B4EC / 6000) % 60) % 10));
        func_0038F5D4(arg0->unk0, func_0038E4BC(arg0->unk0, D_006E41E8), (f32) (((D_0073B4EC / 6000) % 60) / 10));
    } else {
        func_0038DAC8(arg0->unk0, func_0038E4BC(arg0->unk0, D_006E4198), 0xC);
        func_0038F5D4(arg0->unk0, func_0038E4BC(arg0->unk0, D_006E41E8), 10.0f);
        func_0038F5D4(arg0->unk0, func_0038E4BC(arg0->unk0, D_006E41D8), 10.0f);
        func_0038F5D4(arg0->unk0, func_0038E4BC(arg0->unk0, D_006E41C8), 10.0f);
        func_0038F5D4(arg0->unk0, func_0038E4BC(arg0->unk0, D_006E41B8), 10.0f);
        func_0038F5D4(arg0->unk0, func_0038E4BC(arg0->unk0, D_006E41A8), 10.0f);
    }
    func_0038F5D4(arg0->unk0, func_0038E4BC(arg0->unk0, D_006E41F8), (f32) D_0073B4F8);
    func_0038F5D4(arg0->unk0, func_0038E4BC(arg0->unk0, D_006E4200), (f32) ((D_0073B4F4 % 100) / 10));
    func_0038F5D4(arg0->unk0, func_0038E4BC(arg0->unk0, D_006E4208), (f32) (((D_0073B4F4 / 100) % 60) % 10));
    func_0038F5D4(arg0->unk0, func_0038E4BC(arg0->unk0, D_006E4210), (f32) (((D_0073B4F4 / 100) % 60) / 10));
    func_0038F5D4(arg0->unk0, func_0038E4BC(arg0->unk0, D_006E4218), (f32) (((D_0073B4F4 / 6000) % 60) % 10));
    func_0038F5D4(arg0->unk0, func_0038E4BC(arg0->unk0, D_006E4220), (f32) (((D_0073B4F4 / 6000) % 60) / 10));
    if (arg0->unk10 != 0) {
        arg0->unk14 = arg0->unk14 * 1.086f;
        if (arg0->unk14 >= 1.0f) {
            arg0->unk14 = 1.0f;
        }
    } else if (arg0->unk11 != 0) {
        arg0->unk14 = arg0->unk14 * 0.913f;
        if (arg0->unk14 <= 0.0f) {
            arg0->unk14 = 0.0f;
        }
    }
    func_0038DBF8(arg0->unk0, arg0->unk14, 0);
    func_0038DC78(arg0->unk0, func_0038E4BC(arg0->unk0, D_006E4228), 0, 1.0f);
}
