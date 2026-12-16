#include "common.h"

struct Matrix_00277E6C {
    s128 r[4];
    Matrix_00277E6C(void *, const void *);
};

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
register v4sf vz asm("vf0");

struct Name {
    s128 q[2];
    Name(const char *) throw();
    Name(const Name &o) { q[0] = o.q[0]; q[1] = o.q[1]; }
};

struct Self {
    u8 pad0[0x121];
    bool b121;
    u8 pad122[0xAE];
    struct Slot { s16 a, b, c; } slots[10];
    u8 pad20C[4];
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
    s32 mode;
    s32 pad704;
    s32 current;
    u8 pad70C[0x10];
    f32 timer;
    u8 pad720[0xC];
    f32 duration, f730, weight;
    u8 pad738[8];
    void (*next)(Self *);
};


extern "C" {
extern const char D_006FD9E0[];
extern Name D_006FDAB0;
extern f32 D_00635488;
void func_002DA284(Self *);
void func_002DA6B0(Self *);
s32 func_002E1E20(Self *);
f32 func_0054F6A4(Self *, Name, f32, f32) throw();
s32 func_0036252C(const Name &, s128, s32, s32, s32, s32, s32, f32);
void func_00441F40(void *);
Matrix_00277E6C func_00277E6C(void *, const Name &);
}

static inline bool CanRepeat(Self *self)
{
    Self::Slot *slot = &self->slots[self->current];
    if (slot->b > 0 && slot->a <= 0)
        return false;
    return true;
}

extern "C" void func_002DA4A4(Self *self)
{
    if (self->timer == 0) {
        self->duration = func_0054F6A4(self, D_006FDAB0, 1.0f, 0) - D_00635488;
        self->flags &= ~0x20000000;
    }
    self->mode = 7;
    if (self->timer > D_00635488 * 20.0f && self->timer <= D_00635488 * 21.0f)
        func_0036252C(Name(D_006FD9E0), self->q210, 64, 64, 0, 0, 0, 1.0f);
    if (self->flags & 0x1000000)
        self->flags |= 0x40000000;
    self->timer += D_00635488;
    self->flags |= 0x20;
    if (self->flags & 0x1800000)
        self->flags |= 0x1008;
    if (self->phase >= 1.0f)
        self->flags |= 0x20000000;
    if (self->timer >= self->duration) {
        if ((self->flags & 0x20000000) &&
            CanRepeat(self)) {
            self->timer = 0;
            self->flags &= ~0x20000000;
            self->flags |= 0x10;
            self->next = func_002DA284;
        } else {
            self->flags |= 0x10;
            self->timer = 0;
            self->next = func_002DA6B0;
        }
    }
}
