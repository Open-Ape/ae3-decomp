#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));

struct Name {
    s128 q[2];
    /* matching device: copy both quadwords into the by-value argument. */
    Name(const Name &o) { q[0] = o.q[0]; q[1] = o.q[1]; }
};

/* Slot and state field names are inferred from the tests and offsets below. */
struct Slot {
    s16 amount, limit, pad;
    bool ready() const {
        /* matching device: preserve the early return on an empty limited slot. */
        bool value = true;
        if (limit > 0) {
            value = false;
            if (amount <= 0)
                return value;
            value = true;
        }
        return value;
    }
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
extern s32 D_00693A4C;
extern u8 D_00693E80;
extern Name D_006FE400, D_006FE420;
s32 func_002E8E34(Self *);
s32 func_002E1E20(Self *);
s32 func_002E4E0C(Self *, s32);
s32 func_002767B8(Self *, Name, s32);
s32 func_00268D10(s32, Name, s32);
void func_002DED88(Self *);
void func_002E1928(Self *);
void func_002DDED0(Self *);
void func_002DC0F4(Self *);
void func_002DB5E4(Self *);
void func_002D9B94(Self *);
void func_002DD158(Self *);
void func_002DEB0C(Self *);
void func_002DE940(Self *);
void func_002DE6F8(Self *);
void func_002E0C08(Self *);
}

static inline f32 Dot(v4sf a, v4sf b)
{
    v4sf d = __builtin_mips5900_vmul(15, a, b, a);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 x;
    /* matching device: extract the dot product from the low word. */
    __asm__("sll %0,%1,0" : "=r"(x) : "r"(d));
    return x;
}

static inline void change(Self *self, void (*next)(Self *))
{
    self->flags |= 0x10;
    self->next = next;
    self->timer = 0;
}

static inline void selectAction(Self *self, void (*next)(Self *))
{
    self->next = next;
    self->timer = 0;
    self->flags |= 0x10;
}

extern "C" s32 func_002DD4F0(Self *self)
{
    s32 direction = func_002E8E34(self);
    self->flags &= ~0x80000;
    if (func_002E1E20(self))
        return 1;
    if (self->flags & 0x10000000) {
        change(self, func_002DED88);
        return 1;
    }
    if ((D_00693A4C & 1) == 1) {
        if (((self->heldButtons & 0x1000) && (self->pressedButtons & 0x8000)) ||
         ((self->heldButtons & 0x8000) && (self->pressedButtons & 0x1000))) {
            if (D_00693E80)
                self->action = 14;
            change(self, func_002E1928);
            return 1;
        }
    }
    if (self->speed < 0.2f && (self->pressedButtons & 0x1000)) {
        change(self, func_002DDED0);
        return 1;
    }
    if (func_002E4E0C(self, 1) && self->slots[self->selected].ready()) {
        if (self->selected == 2)
            selectAction(self, func_002DC0F4);
        else if (self->selected == 0)
            selectAction(self, func_002DB5E4);
        else if (self->selected == 1)
            selectAction(self, func_002D9B94);
        else if (self->selected == 3)
            selectAction(self, func_002DD158);
        self->flags |= 0x80000;
        return 1;
    }
    if (!(self->flags & 0x800000) && (self->pressedButtons & 0x6000)) {
        if (direction == 2)
            change(self, func_002DEB0C);
        else if (Dot(self->facing, self->worldInput) < -0.5f)
            change(self, func_002DE940);
        else
            change(self, func_002DE6F8);
        return 1;
    }
    if (direction == 1 && self->speed > 0 && Dot(self->v340, self->worldInput) > 0) {
        self->flags |= 0x30;
        self->timer = 0;
        self->next = func_002E0C08;
        return 1;
    }
    if (self->selected == 3 && self->slots[3].ready()) {
        func_002767B8(self, D_006FE400, 1);
        func_00268D10(self->child, D_006FE420, 1);
    }
    return 0;
}
