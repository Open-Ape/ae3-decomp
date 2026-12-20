#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: -fno-optimize-sibling-calls keeps the final call and epilogue. */
/* Layout inferred from the 0xF0 copy, two pairs of 0x50-byte objects and the owner link. */
struct Settings { u128 data[15]; };
struct Entry { u128 data[5]; };
struct Self {
    const void *vt;
    u8 pad[0x5C];
    Settings settings;
    u8 active;
    Entry first[2];
    Entry second[2];
    s32 count;
    u128 state[15];
    Self *owner;
    u8 pad3A4[12];
    f32 timer;
};

extern "C" {
extern const char D_007192D0[], D_006B5680[];
void func_0020AE70(Self *, const char *, s32, const Settings *, s32);
void func_004E1768(Entry *);
void func_0038A8C0(void *, f32);
void func_0037A6DC(f32 *, f32);
void func_0038A5D0(void *, s128);
void func_0038A498(void *, f32, f32);
}

extern "C" void func_005E5474(Self *self, const Settings *settings)
{
    func_0020AE70(self, D_007192D0, 0x3C0, settings, 5);
    self->vt = D_006B5680;
    self->settings = *settings;
    self->active = 0;
    {
        Entry *p = self->first;
        s32 count = 1;
        do {
            func_004E1768(p++);
        } while (--count != -1);
    }
    {
        Entry *p = self->second;
        s32 count = 1;
        do {
            func_004E1768(p++);
        } while (--count != -1);
    }
    /* matching device: keep the zero shared by the state and timer calls in f20. */
    register f32 zero asm("$f20") = 0.0f;
    self->count = 0;
    func_0038A8C0(self->state, zero);
    self->owner = self;
    func_0037A6DC(&self->timer, zero);
    /* matching device: pack the four scalar lanes in EE registers. */
    func_0038A5D0(self->state, m2c_ee_ppacw(m2c_ee_ppacw_bits(zero, zero),
                                            m2c_ee_ppacw_bits(zero, 1.0f)));
    func_0038A498(self->state, zero, 3.0f);
}
