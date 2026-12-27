/* matching device: -mvu0-use-vf1-vf31 for the vector math. */
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));

/* matching device: vf0 is the constant (0, 0, 0, 1). */
register v4sf unit asm("vf0");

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
    Vec4 withW(f32 w) const
    {
        Words t;
        /* matching device: replace the last lane with a packed word interleave. */
        asm("ppacw %0,%1,%2" : "=r"(t) : "r"(w), "r"(q));
        t = __builtin_mips5900_prot3w(t);
        return Vec4((u128)__builtin_mips5900_pcpyld((Pair)t, (Pair)q));
    }
};

static inline Vec4 operator+(Vec4 a, Vec4 b)
{
    v4sf o;
    o = __builtin_mips5900_vadd(15, (v4sf)a.q, (v4sf)b.q, o);
    return Vec4((u128)o);
}

struct Matrix {
    u128 x, y, z, w;
};

struct Slot {
    void (**vt)(Slot *, s32);
};

struct Actor {
    u8 pad[0x30];
    Vec4 position;
    u8 pad40[0xA8];
    f32 radius;
    u8 padEC[0x7C];
    Slot slot;
    u8 pad16C[0x18];
    void *model;
};

/* Filled in by a line test. */
struct Hit {
    Vec4 point;
    u8 pad10[0x1C];
    u8 hit;
};

extern "C" {
void EntityModel_getMatrix(Matrix *, void *);
void drawDebugSphere(u128, u128, f32);
void LineHit_construct(Hit *, u128, u128, s32, s32, s32);
}

static inline Vec4 operator*(const Matrix &m, Vec4 p)
{
    v4sf v = (v4sf)p.q;
    v4sf acc = __builtin_mips5900_vmulbc(15, (v4sf)m.x, v, 1, acc);
    acc = __builtin_mips5900_vmaddbc(15, acc, (v4sf)m.y, v, 2, acc);
    acc = __builtin_mips5900_vmaddbc(15, acc, (v4sf)m.z, v, 4, acc);
    return Vec4((u128)__builtin_mips5900_vmaddbc(15, acc, (v4sf)m.w, v, 8, acc));
}

/* Tests the ground from the actor to four points around it and switches its slot on when all four hit. */
extern "C" void Stone_triggerIfEnclosed(Actor *self)
{
    f32 r = self->radius * 1.2f;
    Matrix frame;
    EntityModel_getMatrix(&frame, self->model);
    Vec4 corner[4] = {
        Vec4(-r, 0.0f, 0.0f, 1.0f),
        Vec4(0.0f, 0.0f, -r, 1.0f),
        Vec4(r, 0.0f, 0.0f, 1.0f),
        Vec4(0.0f, 0.0f, r, 1.0f),
    };
    Vec4 world[4];
    for (s32 i = 0; i < 4; i++) {
        world[i] = frame * corner[i];
        drawDebugSphere(world[i].q, Vec4(1.0f, 0.0f, 0.0f, 1.0f).q, 2.0f);
    }
    s32 hits = 0, i;
    for (i = 0; i < 4; i++) {
        Hit hit;
        Vec4 from = self->position;
        Vec4 to = (from + corner[i]).withW(1.0f);
        LineHit_construct(&hit, from.withW(1.0f).q, to.q, 0, 0, 0);
        if (hit.hit)
            hits++;
    }
    if (hits == 4)
        self->slot.vt[0](&self->slot, 1);
}
