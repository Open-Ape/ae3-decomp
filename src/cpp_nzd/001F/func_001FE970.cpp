#include "common.h"

struct Step;
struct Name {
    s128 a, b;
};
struct Date {
    s32 v[7];
};
struct Src {
    u8 pad0[0x1C];
    Date f1C;
};
struct Node {
    u8 pad0[0x140];
    s32 f140;
};
struct Ent {
    u8 pad0[0xFC];
    Node *fFC;
};
struct Obj {
    u8 pad0[0x238];
    s16 f238[4 * 0x16E];
    u8 fDA8[0x84];
    s32 fE2C[32];
    s32 fEAC[96];
    f32 f102C[64];
    f32 f112C[32];
    f32 f11AC[32];
    f32 f122C[32];
    s32 f12AC;
    s32 f12B0;
    void *f12B4;
    void *f12B8;
    Src *f12BC;
    Date f12C0;
    void *f12DC;
    s32 f12E0;
    u8 f12E4[0x1520 - 0x12E4];
    s32 f1520;
    s32 f1524;
    void BackGround(Step *) __asm__("func_002027A4");
    void SelectBirthday(Step *) __asm__("func_001FF4CC");
    void TodayResult(Step *) __asm__("func_002006C4");
};
typedef void (Obj::*Handler)(Step *);
extern "C" {
extern f32 D_00635488;
u32 func_0025B1E0(Step *);
void func_0025B284(Step *, s32);
void func_0025B2AC(Step *);
void func_0025B2E0(Step *);
void **func_0025B758(Obj *, const char *);
void func_0025B844(Obj *);
s32 func_0026CC60(void);
void func_0026CCF0(f32);
void func_0026CD6C(f32);
bool func_00288498(s32, s32, s32);
void func_00288530(s32);
void func_0028E758(void *, s32, s32, const char *, const char *, const char *);
void func_0028EA44(void *);
void func_0028ED00(void *);
void *func_004D1258(void *, const char *, Handler, s32);
void func_00256DA4(void *, s32, s32, s32, s32);
u32 func_001F7B28(void *);
void *func_00271668(void);
Name Octaword_fromText(const char *) throw();
s32 func_003713F8(void *, const Name &);
void func_00371424(void *, const Name &, s32);
s32 func_0037052C(void *);
void *func_003704E8(void *);
void func_001F0268(void *);
void func_0025D738(void *, s32);
Ent *func_0025DBB4(void *, s32);
s32 func_0023C8D0(Node *, s32, s32, f32);
void func_0023CF94(Node *);
void func_001FE970(Obj *self, Step *step);
}

void func_001FE970(Obj *self, Step *step)
{
    switch (func_0025B1E0(step)) {
    case 0: {
        s32 i, j, k;
        u32 seed;

        func_0026CCF0(0.0f);
        func_00288498(0x21, 0x10, 0x20);
        func_00288498(3, 0x20, 0x20);
        func_0028E758(self->fDA8, 0, 3, "/fortune", "fortune", "ui_yesno");
        if ((u8)func_003713F8(func_00271668(), Octaword_fromText("fortune_today")) == 1) {
            self->fE2C[0] = 1;
        } else {
            self->fE2C[0] = 0;
            self->f102C[0] = self->f112C[0];
            func_00371424(func_00271668(), Octaword_fromText("fortune_today"), 1);
        }
        func_0028E758(self->fDA8, 1, 3, "/fortune", "fortune", "star_botan");
        self->fE2C[1] = 2;
        self->f11AC[1] = 2.0f;
        self->f122C[1] = 2.0f;
        func_0028E758(self->fDA8, 2, 3, "/fortune", "fortune", "star_botan_eff_r");
        self->f11AC[2] = 2.0f;
        self->f122C[2] = 2.0f;
        self->f1520 = -1;
        self->f1524 = -1;
        func_004D1258(self, "BackGround", &Obj::BackGround, 0x10);
        self->f12C0 = self->f12BC->f1C;
        func_00256DA4(self->f12E4, 0xC, 1, 1, 0);
        for (i = 0; i < 0x16E; i++) {
            self->f238[i] = -1;
            self->f238[i + 1 * 0x16E] = -1;
            self->f238[i + 2 * 0x16E] = -1;
            self->f238[i + 3 * 0x16E] = -1;
        }
        seed = func_001F7B28(self->f12B4);
        for (j = 0; j < 0x16E; j++) {
            for (k = 0; k < 4; k++) {
                u32 idx;

                seed *= 5;
                seed += 0xB;
                idx = seed % 0x16E;
                for (;;) {
                    if (*(self->f238 + (k * 0x16E + idx)) == -1) {
                        break;
                    }
                    idx++;
                    if (idx >= 0x16E) {
                        idx = 0;
                    }
                }
                *(self->f238 + (k * 0x16E + idx)) = j;
            }
        }
        func_0025B2AC(step);
        break;
    }
    case 1:
        func_004D1258(self, "SelectBirthday", &Obj::SelectBirthday, 0x10);
        func_0025B2AC(step);
        break;
    case 2:
        if (!func_0025B758(self, "SelectBirthday")) {
            if (self->f12B0) {
                func_0025B284(step, 3);
            } else {
                func_0025B284(step, 8);
            }
        }
        break;
    case 3:
        func_00288530(4);
        func_004D1258(self, "TodayResult", &Obj::TodayResult, 0x10);
        func_0025B2AC(step);
        break;
    case 4:
        if (!func_0025B758(self, "TodayResult")) {
            func_0025B284(step, 1);
        }
        break;
    case 5:
        func_0026CD6C(0.25f);
        func_0025B284(step, 7);
        break;
    case 6:
        func_0026CCF0(0.25f);
        func_0025B284(step, 7);
        break;
    case 7:
        if (!func_0026CC60()) {
            func_0025B2E0(step);
        }
        break;
    case 8:
        if ((u8)func_0037052C(self->f12DC)) {
            func_001F0268(func_003704E8(self->f12DC));
        }
        if (self->f1524 >= 0) {
            func_0025D738(self->f12B8, self->f1524);
        }
        self->f1520 = -1;
        self->f1524 = -1;
        func_0028EA44(self->fDA8);
        func_00288530(3);
        func_00288530(0x21);
        func_0025B844(self);
        break;
    }
    if (self->f1524 >= 0) {
        Node *n = func_0025DBB4(self->f12B8, self->f1524)->fFC;
        func_0023C8D0(n, 1, 0, D_00635488);
        if (n->f140) {
            func_0023CF94(n);
        }
    }
    func_0028ED00(self->fDA8);
}
