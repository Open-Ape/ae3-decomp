/* matching device: -fno-strict-aliasing preserves the order of the settings copy and resets. */
#include "m2c_ee_packed.h"

static inline s32 Equal(u128 value, u128 other)
{
    s128 eq = m2c_ee_pceqw(value, other);
    s32 result;
    /* matching device: pack the lanes and reduce the mask to a boolean. */
    __asm__("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(result) : "r"(eq));
    return result;
}

struct Name {
    u128 lo, hi;
    Name() : lo(0), hi(0) {}
};
/* The constructor copies 0x2D0 bytes and scans 32-byte entries starting at 0x90. */
struct Settings { u128 pad[2]; Name names[21]; u128 tail; };
struct Params { Name key; f32 a, b, c, d, e, f, g; };
struct Self {
    const void *vt;
    u8 pad[0x54];
    const void *vt2;
    u8 flag;
    s32 first, second, time;
    u8 done;
    Settings settings;
    s32 count;
    u8 active;
    u8 pad345[3];
    u8 sub[8];
    u8 running;
    Params state;
    s32 last;
};

static inline bool occupied(const Self *self, s32 count)
{
    Name none;
    u32 offset = count * sizeof(Name);
    const u8 *base = (const u8 *)self + offset;
    /* matching device: add the scaled index to self before applying the name field offset. */
    __asm__("" : "+r"(base));
    bool same = Equal(((const Name *)(base + 0x90))->lo, none.lo) &&
                Equal(((const Name *)(base + 0x90))->hi, none.hi);
    return !same;
}

extern "C" {
extern const char D_007182F0[], D_006B4FA0[], D_006B4FD8[];
void func_0020AE70(Self *, const char *, s32, const Settings *, s32);
void func_0037D5C0(void *);
void func_005D9B64(Params *);
}

extern "C" void func_005D9BD4(Self *self, const Settings *settings)
{
    func_0020AE70(self, D_007182F0, 0x3B0, settings, 5);
    self->vt = D_006B4FA0;
    self->vt2 = D_006B4FD8;
    self->flag = 0;
    self->second = 9;
    self->first = 9;
    self->time = 0;
    self->done = 0;
    self->settings = *settings;
    self->count = 0;
    self->active = 0;
    func_0037D5C0(self->sub);
    self->running = 0;
    func_005D9B64(&self->state);
    self->last = 0;
    while (occupied(self, self->count))
        ++self->count;
}
