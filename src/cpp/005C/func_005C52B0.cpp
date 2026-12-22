#include "common.h"
#include "m2c_ee_packed.h"

/* Layouts inferred from the spawn timer, the mode switch and the name copies. */
struct Quads { s128 lo, hi; };
struct Name {
    /* matching device: written through a union member so the copy keeps the retail order. */
    union { s128 word[2]; char text[32]; };
    void set(const Quads &q) { word[0] = q.lo; word[1] = q.hi; }
};
struct Timer;
/* matching device: the matched definition takes a plain f32 pointer. */
extern "C" void func_0037A6DC(Timer *, f32);
struct Timer {
    f32 time;
    Timer() {}
    Timer(f32 start) { func_0037A6DC(this, start); }
};
struct Self {
    u8 pad[0x70];
    u8 childData[0x310];
    s32 frame;
    u8 list[12];
    u8 position[0xB8];
    s32 active;
    u8 spawned;
    u8 pad44D[0x13];
    s32 mode;
    Timer timer;
    u8 pad468[8];
    u8 done;
};

extern "C" {
/* matching device: the matched definitions use plainer pointer types; these are the types at the calls. */
void func_00379044(void *, void *);
f32 func_0037A6E4(Timer *);
void func_0037A738(Timer *, f32);
s128 *func_0037FEF8(void *);
/* matching device: the matched definition takes (Name *, s32); this call also passes a position and a scale. */
void func_0037A84C(const Name &, s128, f32);
/* matching device: the matched definition declares the second argument as s32. */
void func_005C54C4(void *, Self *, void *);
extern Quads D_00716860, D_00716880, D_007168A0;

void func_005C52B0(Self *self)
{
    Name name;
    func_0037A738(&self->timer, 1.0f);
    switch (self->mode) {
    case 0: {
        if (!(self->frame & 7)) {
            self->spawned = 1;
            void *child = ::operator new(0x310);
            func_005C54C4(child, self, self->childData);
            func_00379044(self->list, child);
        }
        s32 start = !self->active ? func_0037A6E4(&self->timer) > 3.0f : !self->done;
        /* matching device: test the flag as a byte, which keeps the retail mask. */
        if ((u8)start) {
            self->timer = Timer(0.0f);
            name.set(D_00716860);
            func_0037A84C(name, *func_0037FEF8(self->position), 3.0f);
            self->mode = 1;
        }
        break;
    }
    case 1: {
        u8 stop;
        if (!self->active)
            stop = func_0037A6E4(&self->timer) > 0.1f;
        else
            stop = self->done;
        if (stop) {
            self->timer = Timer(0.0f);
            name.set(D_00716880);
            func_0037A84C(name, *func_0037FEF8(self->position), 3.0f);
            name.set(D_007168A0);
            func_0037A84C(name, m2c_ee_vec4_bits(3.0f, -48.0f, -106.0f, 0.0f), 3.0f);
            self->mode = 0;
        }
        break;
    }
    }
}
}
