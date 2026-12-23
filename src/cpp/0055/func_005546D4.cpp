#include "common.h"

// Each step creates, polls or releases a sub-screen. The 32-byte names
// passed by address share one local across the switch.
struct Step;
struct Sub {
    virtual ~Sub();
};
struct Name {
    s128 a, b;
};
struct Pair {
    s32 a, b;
};
struct SubA : Sub {
    u8 pad4[0x8CC];
    s32 f8D0;
    u8 pad8D4[12];
    u8 f8E0[192];
    void *f9A0;
    s32 f9A4;
};
struct SubB : Sub {
    u8 pad4[0xD4C];
    s32 fD50;
    void *fD54;
};
struct SubC : Sub {
    u8 pad4[0x8A4];
    void *f8A8;
    s32 f8AC;
};
struct Obj {
    u8 pad0[0x238];
    Pair f238;

    Sub *f240;
    s32 f244;
    s32 f248;
    s32 f24C;
    s32 f250;
    void *f254;
    u8 pad258[0x8];
    u8 f260;
    u8 pad261[0xf];
    Name f270;

    void *f290;
    u8 f294;
    u8 pad295[0xf];
    u8 f2A4;
    u8 pad2a5[0xb];
    s32 f2B0;
};
extern "C" {
void *func_0041B800(u32);
void func_0041A3B0(void *);
extern Name D_007015C0, D_007015E0, D_00701600, D_00701620, D_00701640, D_00701660, D_00701680, D_007016A0;
extern u8 D_00695470[];
extern u8 D_007016C0[];
void func_0025B284(Step *, s32);
u32 func_0025B1E0(Step *);
void func_002819B0(void *, Name *);
void *func_00281870();
void func_002818B8(void *, Name *);
void func_00254E68(void *, void *);
void func_0026706C(void *);
void func_0026CCF0(f32);
void func_0025B2AC(Step *);
void func_002F8460(void *);
void func_002574F8(void *, Pair *);
s32 func_0025B980(Sub *);
Pair *func_00256F00(void *);
void func_00267658();
void func_002F2674(void *);
void func_002F2CE8(Sub *, s32 *, s32);
void func_00254FF0(void *);
void func_002F96CC(void *);
void func_002FA154(void *);
s32 func_0037052C(void *);
void func_00362D14(void *, s32);
void func_00362C1C(void *);
void Octaword_fromText(void *, void *);
void func_0026CD6C(f32);
void func_0025B844(Obj *);
void func_0025AB98(void *);
void func_005546D4(Obj *, Step *);
}
static inline void Leave(Obj *self, Step *step, s32 next)
{
    func_0025B284(step, next);
    delete self->f240;
    self->f240 = 0;
}
void func_005546D4(Obj *self, Step *step)
{
    Name name;
    switch (func_0025B1E0(step)) {
    case 0:
        name = D_007015C0;
        func_002819B0(func_00281870(), &name);
        name = D_007015E0;
        func_002818B8(func_00281870(), &name);
        {
            void *p = func_0041B800(64);
            func_00254E68(p, D_00695470);
            self->f254 = p;
            func_0026706C(p);
        }
        self->f238.a = 0;
        self->f238.b = 0;
        self->f2B0 = 0;
        self->f248 = 0;
        self->f24C = 0;
        self->f250 = 0;
        func_0026CCF0(0);
        func_0025B2AC(step);
        break;
    case 1: {
        SubA *p = (SubA *)func_0041B800(0x9B0);
        func_002F8460(p);
        self->f240 = p;
        func_002574F8(p->f8E0, &self->f238);
        p->f9A0 = &self->f260;
        p->f9A4 = self->f2B0;
        func_0025B2AC(step);
        break;
    }
    case 2:
        if (!func_0025B980(self->f240)) {
            SubA *p = (SubA *)self->f240;
            self->f238 = *func_00256F00(p->f8E0);
            self->f2B0 = 1;
            if (p->f8D0) {
                if (self->f238.b < 2) {
                    self->f248 = self->f238.b + 1;
                    Leave(self, step, 3);
                } else if (self->f238.b == 2)
                    Leave(self, step, 7);
                else if (self->f238.b == 3)
                    Leave(self, step, 9);
                else
                    Leave(self, step, 11);
            } else
                Leave(self, step, 11);
        }
        break;
    case 3: {
        if (self->f254) {
            func_00267658();
            name = D_00701600;
            func_002819B0(func_00281870(), &name);
        }
        SubB *p = (SubB *)func_0041B800(0xE40);
        func_002F2674(p);
        self->f240 = p;
        func_002F2CE8(p, &self->f248, self->f244);
        p->fD54 = &self->f260;
        func_0025B2AC(step);
        break;
    }
    case 4:
        if (self->f254) {
            void *p = self->f254;
            func_00254FF0(p);
            func_0041A3B0(p);
            self->f254 = 0;
            name = D_00701620;
            func_002818B8(func_00281870(), &name);
        }
        func_0025B2AC(step);
        break;
    case 5:
        if (!func_0025B980(self->f240)) {
            if (((SubB *)self->f240)->fD50)
                self->f2B0 = 0;
            else
                self->f2B0 = 1;
            func_0025B2AC(step);
        }
        break;
    case 6:
        delete self->f240;
        self->f240 = 0;
        name = D_00701640;
        func_002819B0(func_00281870(), &name);
        name = D_00701660;
        func_002818B8(func_00281870(), &name);
        {
            void *p = func_0041B800(64);
            func_00254E68(p, D_00695470);
            self->f254 = p;
            func_0026706C(p);
        }
        func_0025B284(step, 1);
        break;
    case 7: {
        Sub *p = (Sub *)func_0041B800(0x770);
        func_002F96CC(p);
        self->f240 = p;
        func_0025B2AC(step);
        break;
    }
    case 8:
        if (!func_0025B980(self->f240))
            Leave(self, step, 1);
        break;
    case 9: {
        SubC *p = (SubC *)func_0041B800(0x8B0);
        func_002FA154(p);
        self->f240 = p;
        p->f8A8 = &self->f260;
        func_0025B2AC(step);
        break;
    }
    case 10:
        if (!func_0025B980(self->f240)) {
            if (((SubC *)self->f240)->f8AC)
                self->f2B0 = 0;
            delete self->f240;
            self->f240 = 0;
            func_0025B284(step, 1);
        }
        break;
    case 11:
        if (self->f254) {
            func_00267658();
            name = D_00701680;
            func_002819B0(func_00281870(), &name);
        }
        if ((u8)func_0037052C(self->f290)) {
            func_00362D14(self->f290, 0);
            func_00362C1C(self->f290);
            Octaword_fromText(&name, D_007016C0);
            self->f270 = name;
        }
        self->f294 = 0;
        self->f2A4 = 0;
        func_0025B2AC(step);
        break;
    case 12:
        if (self->f254) {
            void *p = self->f254;
            func_00254FF0(p);
            func_0041A3B0(p);
            self->f254 = 0;
            name = D_007016A0;
            func_002818B8(func_00281870(), &name);
        }
        func_0026CD6C(0);
        func_0025B844(self);
        break;
    }
    func_0025AB98(&self->f260);
}
