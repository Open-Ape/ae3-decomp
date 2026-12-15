#include "common.h"

struct Step {
    virtual ~Step();
};
struct Pair {
    s32 a, b;
};
struct Scene {
    virtual ~Scene();
};
struct MenuA {
    u8 pad0[0x238];
    s32 f238;
    u8 pad23C[0x80C - 0x23C];
    s32 f80C;
    void *f810;
    u8 menu[0x10];
    s32 f824;
    u8 pad828[8];
    void *f830;
};
struct MenuB {
    u8 pad0[0x12B4];
    void *f12B4;
    s32 f12B8;
    void *f12BC;
    u8 pad12C0[0x20];
    void *f12E0;
};
struct MenuC {
    u8 pad0[0x748];
    void *f748;
    void *f74C;
    s32 f750;
};
struct Obj {
    u8 pad0[0x238];
    Scene *f238;
    s32 f23C;
    s32 f240;
    u8 f244[8];
    u8 f24C[0x2C0 - 0x24C];
    u8 f2C0[0x50];
    u8 f310[4];
};
extern "C" {
s32 func_0025B1E0(Step *);
void func_0025B2AC(Step *);
void func_0025B284(Step *, s32);
void func_0025B844(Obj *);
s32 func_0025B980(Scene *);
void func_0025AB98(void *);
Pair *func_00256F00(void *);
void func_00256EEC(void *, void *);
void func_0026CD6C(f32);
void func_001FBE34(void *);
void func_001FE57C(void *);
void func_001F3224(void *);
void func_001F7E6C(void *);
void func_004D0884(Obj *, Step *);
}

void func_004D0884(Obj *self, Step *step)
{
    switch (func_0025B1E0(step)) {
    case 0:
        self->f240 = -1;
        func_0025B2AC(step);
        break;
    case 1: {
        MenuA *m = (MenuA *)operator new(0x860);
        func_001FBE34(m);
        m->f810 = self->f310;
        m->f80C = self->f23C;
        m->f830 = self->f2C0;
        self->f238 = (Scene *)m;
        func_00256EEC(m->menu, self->f244);
        m->f238 = self->f240;
        func_0025B2AC(step);
        break;
    }
    case 2:
        if (func_0025B980(self->f238) == 0) {
            MenuA *m = (MenuA *)self->f238;
            Pair *pr = func_00256F00(m->menu);
            ((s32 *)self->f244)[0] = pr->a;
            ((s32 *)self->f244)[1] = pr->b;
            self->f240 = m->f824;
            if (m->f238) {
                func_0025B284(step, 0);
                if (self->f240 == 0)
                    func_0025B284(step, 3);
                else if (self->f240 == 1)
                    func_0025B284(step, 5);
                else
                    func_0025B284(step, 7);
            } else {
                func_0025B284(step, 9);
            }
            if (self->f238)
                delete self->f238;
            self->f238 = 0;
        }
        break;
    case 3: {
        MenuB *m = (MenuB *)operator new(0x1580);
        func_001FE57C(m);
        void *a = self->f310; void *e = self->f2C0; void *c = self->f24C;
        m->f12BC = c;
        m->f12B4 = a;
        m->f12B8 = self->f23C;
        m->f12E0 = e;
        self->f238 = (Scene *)m;
        func_0025B2AC(step);
        break;
    }
    case 4:
    case 6:
    case 8:
        if (func_0025B980(self->f238) == 0) {
            func_0025B284(step, 1);
            if (self->f238)
                delete self->f238;
            self->f238 = 0;
        }
        break;
    case 5: {
        MenuC *m = (MenuC *)operator new(0x8D0);
        func_001F3224(m);
        m->f748 = self->f310;
        m->f74C = self->f24C;
        m->f750 = self->f23C;
        self->f238 = (Scene *)m;
        func_0025B2AC(step);
        break;
    }
    case 7: {
        MenuC *m = (MenuC *)operator new(0xA60);
        func_001F7E6C(m);
        void *a = self->f310;
        m->f74C = self->f24C;
        m->f748 = a;
        self->f238 = (Scene *)m;
        func_0025B2AC(step);
        break;
    }
    case 9:
        func_0026CD6C(0.0f);
        func_0025B844(self);
        break;
    }
    func_0025AB98(self->f2C0);
}
