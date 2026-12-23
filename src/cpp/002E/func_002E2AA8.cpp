#include "common.h"

struct Name {
    s128 q[2];
    Name(const char *) throw();
    Name(const Name &other) { q[0] = other.q[0]; q[1] = other.q[1]; }
};

struct Matrix {
    s128 row[4];
};

struct Effect {
    s128 q;
    Effect(const Effect &);
};

struct Actor {
    u8 pad[0x210];
    s128 pos;
    u8 pad220[0x4D4];
    int flags;
    u8 pad6F8[8];
    int mode;
    u8 pad704[0x18];
    f32 timer, countdown;
    u8 pad724[8];
    f32 duration;
};

extern "C" {
extern f32 D_00635488;
extern char D_006FF700[];
extern Name D_006FF780;
extern Name D_006FF7A0;
extern Name D_006FF7C0;
extern char D_006FF7E0[];
extern char D_006FF7F0[];
extern char D_006FF7F8[];
void func_00208260(int);
char *func_002BEFBC();
int func_0036252C(const Name &, s128, int, int, int, int, int, f32);
f32 func_0054F6A4(Actor *, Name, f32, f32) throw();
void func_00441F40(Matrix *);
s32 func_00277D0C(Actor *, const Name &, Matrix *);
Effect func_00165578(Name, s128);
s32 func_0028FA34(s32, const Name &, f32, f32) throw();
}

extern "C" void func_002E2AA8(Actor *self)
{
    if (self->timer == 0) {
        self->duration = func_0054F6A4(self, D_006FF780, 1.0f, 0);
        self->duration -= D_00635488;
        func_002BEFBC();
        func_0036252C(Name(D_006FF700), self->pos, 64, 64, 0, 0, 0, 1.0f);
        self->countdown = 0;
        Matrix m;
        func_00441F40(&m);
        func_00277D0C(self, Name(D_006FF7A0), &m);
        func_00165578(Name(D_006FF7E0), m.row[3]);
        func_0028FA34(0, Name(D_006FF7F0), 1.0f, 1.0f);
    }
    self->countdown -= D_00635488;
    func_00208260(0);
    if (self->countdown < 0) {
        Matrix m;
        func_00441F40(&m);
        func_00277D0C(self, Name(D_006FF7C0), &m);
        self->countdown = 0.3f;
        func_00165578(Name(D_006FF7F8), m.row[3]);
    }
    self->timer += D_00635488;
    self->mode = 15;
    self->flags |= 0x320;
}
