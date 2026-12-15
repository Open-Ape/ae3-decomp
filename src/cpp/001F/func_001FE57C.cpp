#include "common.h"

struct Step;
struct Base_001FE57C {
    u8 pad0[0xDA8];
};
struct A_001FE57C {
    u8 pad0[0x12C0 - 0xDA8];
};
struct B_001FE57C {
    u8 pad0[0x1C];
};
struct C_001FE57C {
    u8 pad0[0x1C];
};

extern "C" {
void func_0025B550(Base_001FE57C *);
void func_0028E6A4(A_001FE57C *);
void func_00256CD0(B_001FE57C *);
void func_001F792C(C_001FE57C *);
extern void *D_006AD8D8;
}

struct Obj_001FE57C {
    void FortuneToday(Step *) __asm__("func_001FE970");
};
typedef void (Obj_001FE57C::*Handler)(Step *);
extern "C" void *func_004D1258(void *, const char *, Handler, s32);

struct Full_001FE57C {
    void *vt;
    u8 pad4[0xDA8 - 0x4];
    A_001FE57C fDA8;
    C_001FE57C f12C0;
    s32 f12DC;
    u8 pad12E0[4];
    B_001FE57C f12E4;
    B_001FE57C f1300;
    s32 f131C[31];
    s32 f1398[31];
    u8 pad1414[0x1530 - 0x1414];
    C_001FE57C f1530;
};

extern "C" void func_001FE57C(Full_001FE57C *self)
{
    func_0025B550((Base_001FE57C *)self);
    self->vt = &D_006AD8D8;
    func_0028E6A4(&self->fDA8);
    func_001F792C(&self->f12C0);
    self->f12DC = 0;
    func_00256CD0(&self->f12E4);
    func_00256CD0(&self->f1300);
    {
        s32 *p = self->f131C;
        s32 i = 30;
        do {
            *p = 0;
            i--;
            p++;
        } while (i != -1);
    }
    {
        s32 *p = self->f1398;
        s32 i = 30;
        do {
            *p = 0;
            i--;
            p++;
        } while (i != -1);
    }
    func_001F792C(&self->f1530);
    func_004D1258(self, "FortuneToday", &Obj_001FE57C::FortuneToday, 0x10);
}
