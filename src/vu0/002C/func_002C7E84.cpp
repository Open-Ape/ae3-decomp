/* matching device: -mvu0-use-vf1-vf31 enables the vector math. */
#include "common.h"

/* Knock-out sequence: small explosions at random offsets for 200 frames, one large explosion at frame 240, then the
   next state. Field roles are inferred from the calls. */
typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));

/* matching device: vf0 supplies the zero vector for the negation. */
register v4sf vz asm("vf0");

struct Vec4 {
    u128 q;

    Vec4() {}
    Vec4(u128 bits) { q = bits; }
    Vec4(f32 x, f32 y, f32 z, f32 w)
    {
        u128 xy, zw;
        /* matching device: pack each pair of scalar components in a general register. */
        __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
        __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
        q = (u128)__builtin_mips5900_ppacw((v4si)zw, (v4si)xy);
    }
};

static inline Vec4 operator+(const Vec4 &a, const Vec4 &b)
{
    v4sf o;
    o = __builtin_mips5900_vadd(15, (v4sf)a.q, (v4sf)b.q, o);
    return Vec4((u128)o);
}

static inline Vec4 operator-(const Vec4 &a)
{
    v4sf zero, o;
    zero = __builtin_mips5900_vsub(15, vz, vz, zero);
    o = __builtin_mips5900_vsub(15, zero, (v4sf)a.q, o);
    return Vec4((u128)o);
}

struct Name { u128 lo, hi; };
struct Handle { u16 index, generation; };
struct Self {
    Vec4 position;
    u8 pad10[0x20C];
    f32 blend, blendRate;
    u8 pad224[0x18];
    f32 timer;
    u8 pad240[0x48];
    s32 state;
};

extern "C" {
extern f32 D_00635488;
extern u8 D_00698E48[];
extern const char D_006FAEB0[]; /* fx_mgs_Ko_exp1 */
extern const char D_006FAEC0[]; /* fx_mgs_Ko_exp2 */
void func_00165578(Handle *, const Name *, u128);
void func_002C6108(Self *);
void func_002CA28C(Self *, u128, f32);
void Octaword_fromText(Name *, const char *);
f32 func_0036F548(void *, f32, f32);

void func_002C7E84(Self *self)
{
    s32 frame = (s32)(self->timer / D_00635488);
    func_002C6108(self);

    if (frame < 200 && (frame & 3) == 0) {
        f32 x = func_0036F548(D_00698E48, -1.0f, 1.0f) * 20.0f;
        f32 y = func_0036F548(D_00698E48, 0.0f, 1.0f) * 50.0f + 20.0f;
        Vec4 offset(x, y, func_0036F548(D_00698E48, -1.0f, 1.0f) * 60.0f, 0.0f);
        Handle handle;
        Name name;
        Octaword_fromText(&name, D_006FAEB0);
        func_00165578(&handle, &name, (self->position + offset).q);
        func_002CA28C(self, (-offset).q, 3.0f);
        self->blend = func_0036F548(D_00698E48, 0.4f, 0.8f);
        self->blendRate = 0.3f;
    }

    if (frame == 240) {
        Handle handle;
        Name name;
        Octaword_fromText(&name, D_006FAEC0);
        func_00165578(&handle, &name, (self->position + Vec4(0, 10, -45, 0)).q);
        func_002CA28C(self, Vec4(5, 0, 45, 0).q, 15.0f);
        self->blend = 1.0f;
        self->blendRate = 0.01f;
        self->state = 0x25;
    }

    self->timer += D_00635488;
}
}
