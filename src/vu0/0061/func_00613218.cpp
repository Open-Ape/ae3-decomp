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
    f32 x() const { return low(q); }
    f32 y() const { return low((u128)__builtin_mips5900_prot3w((Words)q)); }
    f32 z() const { return low((u128)__builtin_mips5900_pcpyud((Pair)q, (Pair)(u128)0)); }
    Vec4 withW(f32 w) const
    {
        Words t;
        /* matching device: replace the last lane with a packed word interleave. */
        asm("ppacw %0,%1,%2" : "=r"(t) : "r"(w), "r"(q));
        t = __builtin_mips5900_prot3w(t);
        return Vec4((u128)__builtin_mips5900_pcpyld((Pair)t, (Pair)q));
    }

private:
    static f32 low(u128 v)
    {
        f32 f;
        /* matching device: extract the low word before the FPU transfer. */
        asm("sll %0,%1,0" : "=r"(f) : "r"(v));
        return f;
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

struct Actor {
    u8 pad[0xE8];
    f32 radius;
    u8 padEC[0x64];
    void *first, *last;
    u8 pad158[0x2C];
    void *model;
    u8 pad188[4];
    bool grounded;
    Vec4 ground;
    u8 pad1A0[0x4C];
    u8 active;
    u8 pad1ED[7];
    u8 onPath;
};

/* Filled in by a line test. */
struct Hit {
    Vec4 point;
    u8 pad10[0x1C];
    u8 hit;
};

extern "C" {
extern const f32 D_0071CAC0;
void func_00614C60(Actor *);
void func_00614A94(Actor *);
void func_006139A0(void *, void *, s32);
void func_0037E820(Matrix *, void *);
void func_003794F8(u128, u128, f32);
void func_0029023C(Hit *, u128, u128, s32, s32, s32);
}

static inline Vec4 operator*(const Matrix &m, Vec4 p)
{
    v4sf v = (v4sf)p.q;
    v4sf acc = __builtin_mips5900_vmulbc(15, (v4sf)m.x, v, 1, acc);
    acc = __builtin_mips5900_vmaddbc(15, acc, (v4sf)m.y, v, 2, acc);
    acc = __builtin_mips5900_vmaddbc(15, acc, (v4sf)m.z, v, 4, acc);
    return Vec4((u128)__builtin_mips5900_vmaddbc(15, acc, (v4sf)m.w, v, 8, acc));
}

static inline bool below(f32 a, f32 b) { return a < b; }

/* Looks for the ground under the four corners of the actor and keeps the lowest hit as its ground height. */
extern "C" void func_00613218(Actor *self)
{
    if (self->onPath) {
        if (self->active)
            func_00614C60(self);
        return;
    }
    if (self->active) {
        void *last = self->last, *first = self->first;
        self->active = 0;
        self->grounded = 0;
        func_006139A0(first, last, 0);
        Matrix frame;
        func_0037E820(&frame, self->model);
        f32 r = self->radius;
        Vec4 corner[4] = {
            Vec4(-r, 0.0f, -r, 1.0f),
            Vec4(r, 0.0f, -r, 1.0f),
            Vec4(-r, 0.0f, r, 1.0f),
            Vec4(r, 0.0f, r, 1.0f),
        };
        Vec4 world[4];
        s32 i;
        for (i = 0; i < 4; i++) {
            world[i] = frame * corner[i];
            func_003794F8(world[i].q, Vec4(0.0f, 1.0f, 0.0f, 1.0f).q, 7.0f);
        }
        f32 lowest = D_0071CAC0;
        s32 hits = 0;
        for (i = 0; i < 4; i++) {
            Hit hit;
            Vec4 bottom = (world[i] + Vec4(0.0f, -3.0f, 0.0f, 1.0f)).withW(1.0f);
            Vec4 top = (world[i] + Vec4(0.0f, 3.0f, 0.0f, 1.0f)).withW(1.0f);
            func_0029023C(&hit, top.q, bottom.q, 0, 0, 0);
            if (hit.hit) {
                f32 y = hit.point.y();
                hits++;
                if (below(y, lowest))
                    lowest = y;
            }
        }
        if (hits > 0) {
            self->grounded = true;
            Vec4 center = frame * Vec4((u128)unit);
            self->ground = Vec4(center.x(), lowest, center.z(), 0.0f);
        }
        func_00614A94(self);
    }
    func_00614C60(self);
}
