#include "common.h"

struct Matrix_00277E6C {
    s128 r[4];
    Matrix_00277E6C(void *, const void *);
};

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
/* matching device: VU constant vector */
register v4sf vz asm("vf0");

struct Name {
    s128 q[2];
    Name(const char *) throw();
    Name(const Name &o) { q[0] = o.q[0]; q[1] = o.q[1]; }
};

struct Self {
    u8 pad0[0x121];
    bool b121;
    u8 pad122[0xEE];
    u128 q210;
    v4sf v220, v230;
    u8 pad240[0xA0];
    s128 axis, pos;
    u8 pad300[0x40];
    v4sf v340;
    u8 pad350[16];
    u128 q360;
    u8 pad370[0x368];
    f32 phase;
    u8 pad6DC[0x18];
    s32 flags;
    u8 pad6F8[8];
    s32 s700;
    u8 pad704[0x18];
    f32 timer;
    u8 pad720[0xC];
    f32 duration, f730, weight;
    u8 pad738[8];
    void (*next)(Self *);
};


extern "C" {
extern const char D_006FD990[];
extern Name D_006FDA60, D_006FDA80;
extern f32 D_00635488;
void func_002DA4A4(Self *);
void func_002DA6B0(Self *);
s32 func_002E1E20(Self *);
f32 func_0054F6A4(Self *, Name, f32, f32) throw();
s32 func_0036252C(const Name &, s128, s32, s32, s32, s32, s32, f32);
void func_00441F40(void *);
Matrix_00277E6C func_00277E6C(void *, const Name &);
}

extern "C" void func_002DA284(Self *self)
{
    if (self->timer == 0) {
        self->duration = func_0054F6A4(self, D_006FDA60, 1.0f, 0);
        self->timer += D_00635488;
        func_0036252C(Name(D_006FD990), self->q210, 64, 64, 0, 0, 0, 1.0f);
    }
    self->s700 = 7;
    if (self->flags & 0x1000000)
        self->flags |= 0x40000000;
    if (self->phase <= 0.9f)
        self->timer += D_00635488;
    else
        self->timer = D_00635488;
    self->flags |= 0x840;
    if (func_002E1E20(self)) {
        self->flags &= ~0x40000000;
    } else {
        if (self->flags & 0x1800000)
            self->flags |= 0x1008;
        if (self->phase <= 0.1f) {
            if (self->timer < D_00635488 * 20.0f) {
                s128 m[4];
                func_00441F40(m);
                Matrix_00277E6C tmp = func_00277E6C(self, Name(D_006FDA80));
                self->flags |= 0x410;
                m[0] = tmp.r[0];
                m[1] = tmp.r[1];
                m[2] = tmp.r[2];
                m[3] = tmp.r[3];
                self->pos = m[3];
                self->axis = m[2];
                self->next = func_002DA4A4;
                self->timer = 0;
            } else {
                self->timer = 0;
                self->flags |= 0x10;
                self->next = func_002DA6B0;
            }
        }
    }
}
