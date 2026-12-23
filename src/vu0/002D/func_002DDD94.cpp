#include "common.h"

struct Matrix_00277E6C {
    s128 r[4];
    Matrix_00277E6C(void *, const void *);
};

struct Name {
    s128 q[2];
    Name(const char *) throw();
    Name(const Name &o) { q[0] = o.q[0]; q[1] = o.q[1]; }
};

/* The class of src/vu0_nzd/002D/movement_states.cpp, with its member names. */
struct Self {
    u8 pad0[0x6D4];
    f32 speed;
    u8 pad6D8[0x1C];
    s32 flags;
    u8 pad6F8[0x24];
    f32 timer;
    u8 pad720[0xC];
    f32 duration;
    u8 pad730[16];
    void (*next)(Self *);
};

extern "C" {
extern f32 D_00635488;
s32 func_002DD4F0(Self *);
void func_002DD880(Self *);
extern const char D_006FE540[], D_006FE550[];
extern Name D_006FE520;
f32 func_0054F6A4(Self *, Name, f32, f32) throw();
Matrix_00277E6C func_00277E6C(void *, const Name &);
void func_002BDF00(s32, s32);
}

extern "C" void func_002DDD94(Self *self)
{
    if (self->timer == 0) {
        self->duration = func_0054F6A4(self, Name(D_006FE540), 1.0f, 0);
        self->duration -= D_00635488;
        Matrix_00277E6C m = func_00277E6C(self, Name(D_006FE520));
        Name name(D_006FE550);
        func_002BDF00((s32)m.r, (s32)&name);
    }
    if (!func_002DD4F0(self)) {
        self->flags |= 0x20;
        self->timer += D_00635488;
        if (self->timer >= self->duration || self->speed > 0 || (self->flags & 0x800000)) {
            self->flags |= 0x10;
            self->timer = 0;
            self->next = func_002DD880;
        }
    }
}
