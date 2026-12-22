/* matching device: -mvu0-use-vf1-vf31 for the plane tests. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long Pair __attribute__((mode(V2DI)));

/* Layouts inferred from the plane tests and the calls below. */
struct State {
    virtual void unused0();
    virtual void unused1();
    virtual s32 kind();
};
struct Owner {
    u8 pad[4];
    State *state;
    u8 pad08[0x810 - 8];
    Vec normal;
};
struct Self {
    void *vt;
    Owner *owner;
};
struct Triangle;
struct WallSet {
    u8 pad[0x10];
    Triangle *triangle;
    u8 pad14[0xC];
    Vec plane[3];
};

struct Vec4 {
    u128 q;
    Vec4(f32 x, f32 y, f32 z, f32 w)
    {
        u128 xy, zw;
        /* matching device: pack the scalar pairs before joining them into one quadword. */
        asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
        asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
        q = (u128)__builtin_mips5900_ppacw((Words)zw, (Words)xy);
    }
};

extern "C" {
/* matching device: the definition names its own state machine type. */
s32 func_001728F8(Owner *, s32);
/* matching device: the definition takes the same arguments as raw quadwords. */
void func_00185F9C(const Vec *, const Vec *, const Vec4 &, u8, f32);
/* matching device: the definition names its own shape type. */
Vec func_0021B468(Triangle *);
/* matching device: the definition takes an integer vector. */
f32 func_0049E974(Vec);
}

static inline f32 getX(Vec v)
{
    f32 x;
    /* matching device: extract the low word without a conversion. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

static inline f32 getW(Vec v)
{
    return getX((Vec)__builtin_mips5900_prot3w((Words)__builtin_mips5900_pcpyud((Pair)v, (Pair)(u128)0)));
}

static inline f32 dot(Vec a, Vec b)
{
    Vec d = __builtin_mips5900_vmul(15, a, b, a);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    return getX(d);
}

static inline bool bit(u32 mask, s32 i) { return mask >> i & 1; }
static inline const Vec *at(const WallSet *walls, s32 i) { return &walls->plane[i]; }

extern "C" void func_0017023C(Self *self, const WallSet *walls, const Vec *point, s32 mode, u32 mask)
{
    s32 index = -1;
    for (s32 i = 0; i < 3; i++) {
        if (bit(mask, i)) {
            index = i;
            break;
        }
    }
    Triangle *triangle = walls->triangle;
    switch (self->owner->state->kind()) {
    case 3:
        func_001728F8(self->owner, 12);
        break;
    case 10:
        if (mode == 0 || mode == 2)
            self->owner->normal = func_0021B468(triangle);
        else {
            const Vec *plane = at(walls, index);
            if (dot(*plane, self->owner->normal) + getW(*plane) < 0.0f)
                self->owner->normal = func_0021B468(triangle);
        }
        break;
    case 8:
        if (mode == 0 || mode == 2) {
            func_001728F8(self->owner, 9);
        } else {
            func_00185F9C(at(walls, index), point, Vec4(1.0f, 0.0f, 0.0f, 0.5f), 1, 10.0f);
            Vec plane = *at(walls, index);
            if (dot(plane, self->owner->normal) + func_0049E974(plane) < 0.0f)
                func_001728F8(self->owner, 9);
        }
        break;
    }
}
