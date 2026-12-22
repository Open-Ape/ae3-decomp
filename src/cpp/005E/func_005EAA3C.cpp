#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
/* func_00165578 takes the position as a one-quadword structure. */
struct Vec4 { s128 q; };
/* matching device: vector halves order the last name's loads after the hit side store. */
struct Name { Vec lo, hi; };
struct Handle { s16 index, serial; };
struct Effect { u8 pad[0x40]; s128 scale; };

/* Field names follow func_005EC584, which reads the hit state set here. */
struct Self {
    u8 pad[0x30];
    Vec4 pos;
    u8 pad40[0xB50];
    f32 hitTime;
    bool hit;
    u8 padB95[0xF];
    s32 hitSide;
    u8 padBA8[0x5C];
    bool active;
};

/* matching device: pack the x and y pair before the z and w pair. */
static inline s128 vec4(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}

extern "C" {
extern const Name D_00719A00, D_00719A20, D_00719A40;
extern const char D_00719A60[];
void func_0035AB88(Name *, const char *);
void func_00165578(Handle *, const Name *, Vec4);
Effect *func_001652A8(Handle *);
s32 func_0036252C(const Name *, s128, s32, s32, u8, s32, u8, f32);
s32 func_0028FA34(s32, const Name &, f32, f32);

/* Takes a hit: one effect and two sounds. Ignored while inactive and until the hit timer has passed one. */
s32 func_005EAA3C(Self *self, s32, s32 side)
{
    if (self->active && self->hitTime > 1.0f) {
        Handle handle;
        Name name;
        func_0035AB88(&name, D_00719A60);
        func_00165578(&handle, &name, self->pos);
        func_001652A8(&handle)->scale = vec4(3.0f, 3.0f, 3.0f, 1.0f);
        name = D_00719A00;
        func_0036252C(&name, self->pos.q, 64, 64, 0, 0, 0, 1.0f);
        name = D_00719A20;
        func_0036252C(&name, self->pos.q, 64, 64, 0, 0, 0, 1.0f);
        self->hitSide = side;
        Vec lo = D_00719A40.lo, hi = D_00719A40.hi;
        self->hit = true;
        name.lo = lo;
        name.hi = hi;
        self->hitTime = 0.0f;
        func_0028FA34(0, name, 1.0f, 1.0f);
        return 1;
    }
    return 0;
}
}
