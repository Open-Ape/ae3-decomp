#include "common.h"

/* Field roles inferred from the copied settings, two timer calls and two table addresses. */
struct Settings { u128 data[16]; };
struct Self {
    const void *vt;
    u8 pad[0x5C];
    Settings settings;
    u8 active;
    s32 slots[9];
    f32 start, end;
    const void *vt2;
    u8 flag;
    s32 first, second;
    f32 time;
    u8 done;
    u8 pad1A5[3];
    u8 sub[8];
};

extern "C" {
extern const char D_00719020[], D_006B5588[], D_006B55C0[];
void func_0020AE70(Self *, const char *, s32, const Settings *, s32);
void func_0037A6DC(f32 *, f32);
void func_0037D5C0(void *);
}

extern "C" void func_005E372C(Self *self, const Settings *settings)
{
    /* matching device: preserve the two temporary quadwords below the timer. */
    u128 scratch[2];
    f32 initial;
    func_0020AE70(self, D_00719020, 0x1B0, settings, 5);
    self->vt = D_006B5588;
    self->settings = *settings;
    /* matching device: keep the zero shared by the timer calls in f20. */
    register f32 zero asm("$f20") = 0.0f;
    self->active = 0;
    self->slots[0] = 0;
    self->slots[1] = 0;
    self->slots[2] = 0;
    self->slots[3] = 0;
    self->slots[4] = 0;
    self->slots[5] = 0;
    self->slots[6] = 0;
    self->slots[7] = 0;
    self->slots[8] = 0;
    func_0037A6DC(&self->start, zero);
    func_0037A6DC(&self->end, zero);
    self->vt2 = D_006B55C0;
    self->flag = 0;
    self->second = 9;
    self->first = 9;
    self->time = zero;
    self->done = 0;
    func_0037D5C0(self->sub);
    func_0037A6DC(&initial, 100.0f);
    self->end = initial;
}
