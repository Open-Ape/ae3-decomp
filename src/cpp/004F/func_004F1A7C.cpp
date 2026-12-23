#include "common.h"

struct Step {
    virtual ~Step();
};
struct Pair {
    s32 a, b;
};
struct Name {
    s128 a, b;
    Name() {}
    Name(const Name &o) { a = o.a; b = o.b; }
    Name &operator=(const Name &o) { a = o.a; b = o.b; return *this; }
};
struct Scene {
    virtual ~Scene();
    u8 pad4[0x90C - 4];
    s32 f90C;
    u8 pad910[0xA90 - 0x910];
    u8 menu[0xB50 - 0xA90];
};
struct Obj {
    u8 pad0[0x238];
    s32 f238;
    s32 f23C;
    Scene *f240;
    u8 pad244[8];
    s32 f24C;
};
extern "C" {
#ifdef VERSION_SCPS_15096
/* matching device: with an enum type the test of the number stays behind the store of an int. For this reason the file
   does not use isDemo() of demo_disc.h, which reads the number as an int. */
enum Mode { ModeZero, ModeOne };
extern Mode D_006354CC;
#else
extern u8 D_00647930;
#endif
extern Name D_006E7640;
extern Name D_006E7660;
s32 func_0025B1E0(Step *);
void func_0025B2AC(Step *);
void func_0025B284(Step *, s32);
void func_0025B844(Obj *);
s32 func_0025B980(Scene *);
Pair *func_00256F00(void *);
void func_002574F8(void *, void *);
void *func_00271668();
s32 func_003713F8(void *, void *);
void func_0026CCF0(f32);
void func_0022E58C(void *);
void func_004F1A7C(Obj *, Step *);
}

static inline bool Has(const Name &n, Name &c)
{
    void *p = func_00271668();
    c = n;
    return (u8)func_003713F8(p, &c);
}

void func_004F1A7C(Obj *self, Step *step)
{
    switch (func_0025B1E0(step)) {
    case 0: {
        s32 flag = 0;
        Name n1, n2;
        if (Has(D_006E7640, n1) || Has(D_006E7660, n2))
            flag = 1;
        self->f238 = 0;
#ifdef VERSION_SCPS_15096
        if (D_006354CC == ModeOne)
#else
        if (D_00647930)
#endif
            flag = 0;
        self->f23C = flag;
        func_0026CCF0(0.0f);
        func_0025B2AC(step);
        break;
    }
    case 1: {
        void *s = operator new(0xB50);
        func_0022E58C(s);
        self->f240 = (Scene *)s;
        func_002574F8(((Scene *)s)->menu, &self->f238);
        func_0025B2AC(step);
        break;
    }
    case 2:
        if (func_0025B980(self->f240) == 0) {
            Scene *sc = self->f240;
            Pair *pr = func_00256F00(sc->menu);
            self->f238 = pr->a;
            self->f23C = pr->b;
            s32 v = sc->f90C;
            self->f24C = v;
            if (v) {
                if (self->f240)
                    delete self->f240;
                self->f240 = 0;
                func_0025B284(step, 3);
            }
        }
        break;
    case 3:
        func_0025B844(self);
        break;
    }
}
