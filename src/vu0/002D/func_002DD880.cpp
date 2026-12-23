#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
register v4sf vz asm("vf0");

struct Name {
    s128 q[2];
    Name(const char *) throw();
    Name(const Name &o) { q[0] = o.q[0]; q[1] = o.q[1]; }
};

struct Slot {
    s16 amount, limit, pad;
    bool ready() const { return limit <= 0 || amount > 0; }
};

/* The class of src/vu0_nzd/002D/movement_states.cpp, with its member names. */
struct Self {
    u8 pad0[0x11D];
    bool idle;
    u8 pad11E[0xB2];
    Slot slots[4];
    u8 pad1E8[0x28];
    u128 position;
    v4sf facing, motion;
    u8 pad240[0xA0];
    s128 axis, pos;
    u8 pad300[0x40];
    v4sf v340;
    u8 pad350[0x330];
    v4sf worldInput;
    u8 pad690[0x44];
    f32 speed, rightSpeed;
    s32 pressedButtons, heldButtons;
    u8 pad6E4[0x10];
    s32 flags;
    u8 pad6F8[8];
    s32 mode, action, selected;
    u8 pad70C[0x10];
    f32 timer, secondTimer;
    u8 pad724[8];
    f32 duration, f730, weight, height, f73C;
    void (*next)(Self *);
    u8 pad744[12];
#ifndef VERSION_SCPS_15096
    f32 scale;   /* not in the Japanese version: what follows is 4 bytes lower there */
#endif
    u8 pad754[4];
#ifndef VERSION_SCPS_15096
    bool active; /* not in the Japanese version */
#endif
    s32 child, f760, f764, f768, f76C, f770, f774, state;
};

extern "C" {
extern f32 D_00635488;
extern Name D_006FE450, D_006FE470, D_006FE490, D_006FE4B0, D_006FE4D0;
s32 func_002DD4F0(Self *);
s32 func_002E86D0(Self *, f32);
void func_00277118(Self *, u32, f32);
void func_002EA7D8(s32, s32, s32);
s32 func_002EB150();
f32 func_0054F6A4(Self *, Name, f32, f32) throw();
void func_002DF428(Self *);
void func_002DF250(Self *);
void func_002DDC54(Self *);
void func_002DDD94(Self *);
}

static inline f32 Dot(v4sf a, v4sf b, bool reserve = true)
{
    /* matching device: reserve vf2 during the facing test */
    if (reserve) asm("" ::: "vf2");
    v4sf d = __builtin_mips5900_vmul(15, a, b, d);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 x;
    __asm__("sll %0,%1,0" : "=r"(x) : "r"(d));
    return x;
}

static inline bool facing(Self *self)
{
    return Dot(self->facing, self->worldInput) < -0.9f && Dot(self->facing, self->v340) > 0.f;
}

static inline void change(Self *self, void (*next)(Self *))
{
    self->next = next;
    self->timer = 0;
    self->flags |= 0x10;
}

extern "C" void func_002DD880(Self *self)
{
    if (self->timer == 0) {
        func_0054F6A4(self, D_006FE450, 1.f, 0);
        self->timer += D_00635488;
        self->secondTimer = 0;
    }
    if (func_002DD4F0(self))
        return;
    if (self->flags & 0x800000) {
        func_0054F6A4(self, D_006FE470, 1.f, 0);
        self->secondTimer = 0;
        return;
    }
    if (self->speed > 0.4f && func_002E86D0(self, 8.f)) {
        if (facing(self)) {
            change(self, func_002DF428);
            return;
        }
        if (self->timer > D_00635488 * 15.f) {
            change(self, func_002DF250);
            return;
        }
        if (Dot(self->facing, self->v340, false) < 0.f)
            self->timer += D_00635488;
    } else {
        self->timer = D_00635488;
    }
    if (self->speed > 0.8f) {
        func_0054F6A4(self, D_006FE490, 1.f, 0);
        func_00277118(self, 0, self->speed * 0.6666666f);
        self->mode = 22;
        if (self->f76C)
            func_002EA7D8(self->f768, self->f76C, 1);
        self->secondTimer = 0;
    } else if (self->speed > 0) {
        func_0054F6A4(self, D_006FE4B0, 1.f, 0);
        func_00277118(self, 0, self->speed * 1.5f);
        self->secondTimer = 0;
        self->mode = 17;
    } else {
        func_0054F6A4(self, D_006FE4D0, 1.f, 0);
        self->mode = 14;
    }
    self->secondTimer += D_00635488;
    if (self->secondTimer > 60.f)
        change(self, func_002DDC54);
    else if (self->secondTimer > 5.f && self->state != func_002EB150() && func_002EB150() == 1)
        change(self, func_002DDD94);
}
