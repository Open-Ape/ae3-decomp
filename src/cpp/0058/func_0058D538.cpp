#include "common.h"
#include "m2c_ee_packed.h"

struct Name { s128 lo, hi; };
/* matching device: the nontrivial 16-byte return uses a hidden result pointer. */
struct Result {
    s128 value;
    Result(const Result &other) : value(other.value) {}
};
/* Field names are inferred from the arguments and the two countdowns. */
struct Params { s128 first, second; s32 kind; f32 range, angle, time; };
struct Body {
    u8 pad[0x20];
    s128 pos;
    u8 pad30[0x2C];
    f32 y;
    u8 pad60[0x80];
    s128 dir;
    u8 padF0[0x2E0];
    Body *linked;
    u8 pad3D4[0x4E4];
    s32 status;
};
struct Self {
    u8 pad[0x20];
    Body *body;
    u8 pad24[0x174];
    u8 turn;
    s32 timer;
    s32 soundTimer;
};

extern "C" {
extern const char D_0070BC50[], D_0070B720[];
Name Octaword_fromText(const char *);
Result func_00165518(const Name &, s128, s128);
void func_0020C0F8(f32, f32, f32, f32);
void func_00349B50(Body **, const char *);
void func_00346498(u8 *, f32);
s32 func_003501C8(void *, const void *, s32, s32);
}

static inline s128 SetY(s128 pos, f32 y)
{
    s128 low;
    /* matching device: insert the scalar into the second word of the low half. */
    __asm__("pextlw %0,%1,%2" : "=r"(low) : "r"(y), "r"(pos));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(pos, pos), low);
}

/* matching device: pack XY first so the position load precedes the scalar transfer. */
static inline s128 UnitXYZ(f32 one, f32 zero)
{
    s128 xy = m2c_ee_ppacw_bits(one, one);
    s128 zw = m2c_ee_ppacw_bits(zero, one);
    return m2c_ee_ppacw(zw, xy);
}

extern "C" s32 func_0058D538(Self *self)
{
    Body *body = self->body;
    if (--self->soundTimer == 0) {
        f32 zero = 0.0f;
        f32 one = 1.0f;
        func_00165518(Octaword_fromText(D_0070BC50), SetY(body->pos, body->y), UnitXYZ(one, zero));
        func_0020C0F8(0.3f, 3.0f, one, zero);
        func_00349B50(&body->linked, D_0070B720);
    }
    if (--self->timer == 0) {
        if (self->turn)
            func_00346498((u8 *)body, 60.0f);
        Params params;
        params.second = body->dir;
        params.first = 0;
        params.kind = 8;
        params.range = 30.0f;
        params.angle = 3.1415923f;
        params.time = 20.0f;
        if (func_003501C8(body, &params, 4, 19))
            return 3;
    }
    self->body->status = 0;
    return 5;
}
