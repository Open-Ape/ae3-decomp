/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector operations. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));

struct Name { u128 lo, hi; };

struct Self {
    u8 pad0[0x10];
    Name name;
    u8 pad30[0x100 - 0x30];
    f32 heading, radius, height;
    u8 pad10C[0x390 - 0x10C];
    Vec position;
    u8 pad3A0[0x400 - 0x3A0];
    Vec center;
    u8 pad410[0x470 - 0x410];
    u8 state;
    u8 pad471[0x490 - 0x471];
    s32 frames;
};

extern "C" {
u128 getPlayerPosition();
f32 fastSin(f32);
f32 fastCos(f32);
s32 BarEntity_isPlayerNear(Self *);
void cameras_changeByName(const Name *, s32, f32);
void cameras_change(s32, s32, f32);
s32 playerCamera_find();
void BarEntity_updateCamera(Self *);
}

struct Vec4 {
    u128 q;
    Vec4() {}
    Vec4(u128 bits) { q = bits; }
    Vec4(f32 x, f32 y, f32 z, f32 w)
    {
        u128 xy, zw;
        /* matching device: pack the scalar pairs before joining them into one quadword. */
        asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
        asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
        q = (u128)__builtin_mips5900_ppacw((Words)zw, (Words)xy);
    }
};

static inline Vec4 operator+(const Vec4 &a, const Vec4 &b)
{
    Vec o;
    o = __builtin_mips5900_vadd(15, (Vec)a.q, (Vec)b.q, o);
    return Vec4((u128)o);
}

/* Places the camera of the pole around the player, switches to it four frames after he comes near, and back to his own
 * camera when he leaves. */
void BarEntity_updateCamera(Self *self)
{
    Vec4 center = getPlayerPosition();
    *(Vec4 *)&self->center = center;
    f32 angle = self->heading * 0.01745329052f;
    f32 x = self->radius * fastCos(angle);
    f32 y = self->height;
    f32 z = self->radius * fastSin(angle);
    *(Vec4 *)&self->position = center + Vec4(x, y, z, 0.0f);
    switch (self->state) {
    case 0:
        if (BarEntity_isPlayerNear(self) == 1) {
            self->state = 1;
            self->frames = 0;
        }
        break;
    case 1:
        if (++self->frames == 4) {
            Name name = self->name;
            cameras_changeByName(&name, 0, 2.0f);
        }
        if (!BarEntity_isPlayerNear(self)) {
            cameras_change(playerCamera_find(), 0, 2.0f);
            self->state = 0;
        }
        break;
    }
}
