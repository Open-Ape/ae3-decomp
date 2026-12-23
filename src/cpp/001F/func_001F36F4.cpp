#include "common.h"

struct Step;
struct Name {
    s128 a, b;
};
struct Pair {
    s32 a, b;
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
    u8 pad0[0x23C];
    u8 f23C[0x2C0 - 0x23C];
    s32 f2C0[32];
    s32 f340[96];
    f32 f4C0[(0x74C - 0x4C0) / 4];
    Src *f74C;
    void *f750;
    s32 f754;
    u8 pad758[0x7D8 - 0x758];
    Date f7D8;
    u8 pad7F4[0x88C - 0x7F4];
    s32 f88C;
    s32 f890;
    s32 f894;
    s32 f898;
    s32 f89C;
    void *f8A0;
    void BackGround(Step *) __asm__("func_001F6A58");
    void SelectSigns(Step *) __asm__("func_001F3B04");
};
typedef void (Obj::*Handler)(Step *);
extern "C" {
extern f32 D_00635488;
u32 func_0025B1E0(Step *);
void func_0025B284(Step *, s32);
void func_0025B2AC(Step *);
void func_0025B2E0(Step *);
s32 func_0025B758(Obj *, const char *);
void func_0025B844(Obj *);
s32 func_0026CC60(void);
void func_0026CCF0(f32);
void func_0026CD6C(f32);
bool func_00288498(s32, s32, s32);
void func_00288530(s32);
void func_0028E758(void *, s32, s32, const char *, const char *, const char *);
void func_0028E96C(void *, s32, s32, const char *);
void func_0028EA44(void *);
void func_0028ED00(void *);
void *func_004D0F84(void *, const char *, Handler, s32);
s32 func_001F6F88(Src *, Date *);
void *func_00271668(void);
void func_00371424(void *, const Name &, s32);
Name Octaword_fromText(const char *) throw();
s32 func_0037052C(void *);
void *func_003704E8(void *);
void func_001F0268(void *);
void func_0025D738(void *, s32);
Ent *func_0025DBB4(void *, s32);
s32 func_0023C8D0(Node *, s32, s32, f32);
void func_0023CF94(Node *);
void func_001F36F4(Obj *self, Step *step);
}

void func_001F36F4(Obj *self, Step *step)
{
    switch (func_0025B1E0(step)) {
    case 0: {
        s32 none = -1;
        func_0026CCF0(0.0f);
        func_00288498(3, 0x20, 0x20);
        func_0028E758(self->f23C, 0, 3, "/fortune", "fortune", "ui_yesno");
        func_0028E758(self->f23C, 1, 3, "/fortune", "fortune", "ura_navi_mes");
        self->f340[1] |= 0x10;
        func_0028E96C(self->f23C, 5, 1, "cancelName");
        self->f2C0[5] = 0;
        self->f340[5] = 2;
        self->f4C0[5] = 0.0f;
        func_0028E96C(self->f23C, 6, 1, "decideName");
        self->f340[6] = 2;
        self->f4C0[6] = 0.0f;
        func_0028E96C(self->f23C, 7, 1, "decideName");
        self->f4C0[7] = 0.0f;
        self->f340[7] = 8;
        func_0028E96C(self->f23C, 8, 1, "decideBase");
        self->f340[8] = 8;
        func_0028E96C(self->f23C, 9, 1, "buttonCross");
        self->f340[9] = 8;
        func_0028E96C(self->f23C, 10, 1, "buttonCircle");
        self->f340[10] = 8;
        func_0028E758(self->f23C, 11, 3, "/fortune", "fortune", "hukidashi_r");
        self->f2C0[11] = 4;
        self->f88C = none;
        self->f890 = none;
        self->f894 = none;
        self->f898 = none;
        func_004D0F84(self, "BackGround", &Obj::BackGround, 0x10);
        {
            Src *src = self->f74C;
            self->f7D8 = src->f1C;
            self->f754 = func_001F6F88(src, &src->f1C);
        }
        {
            void *t = func_00271668();
            const Name &n = Octaword_fromText("fortune_12signs");
            register void *table asm("$4") = t; /* matching device: register pin */
            s32 one = 1;

            /* matching device: opaque constant read after the pin; gives retail's a0, a2, a1 argument order */
            __asm__("" : "+r"(one) : "r"(table));
            func_00371424(table, n, one);
        }
        func_0025B2AC(step);
        break;
    }
    case 1:
        func_004D0F84(self, "SelectSigns", &Obj::SelectSigns, 0x10);
        func_0025B2AC(step);
        break;
    case 2:
        if (!func_0025B758(self, "SelectSigns")) {
            func_0025B284(step, 6);
        }
        break;
    case 3:
        func_0026CD6C(0.25f);
        func_0025B284(step, 5);
        break;
    case 4:
        func_0026CCF0(0.25f);
        func_0025B284(step, 5);
        break;
    case 5:
        if (!func_0026CC60()) {
            func_0025B2E0(step);
        }
        break;
    case 6:
        if ((u8)func_0037052C(self->f8A0)) {
            func_001F0268(func_003704E8(self->f8A0));
        }
        if (self->f890 >= 0) {
            func_0025D738(self->f750, self->f890);
        }
        self->f88C = -1;
        self->f890 = -1;
        func_0028EA44(self->f23C);
        func_00288530(3);
        func_00288530(0x21);
        func_0025B844(self);
        break;
    }
    if (self->f890 >= 0) {
        Node *n = func_0025DBB4(self->f750, self->f890)->fFC;
        func_0023C8D0(n, 1, 0, D_00635488);
        if (n->f140) {
            func_0023CF94(n);
        }
    }
    func_0028ED00(self->f23C);
}
