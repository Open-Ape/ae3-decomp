/* matching device: -Os -G0 -mvu0-use-vf1-vf31 for the VU0 builtins. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: vf0 supplies the unit W lane. */
register Vec unit asm("vf0");

/* matching device: the compiler rejects a direct cast of an inlined vector result. */
static inline s128 Bits(Vec v) { return (s128)v; }

static inline f32 Low(s128 v)
{
    f32 f;
    /* matching device: read the low word as a scalar. */
    asm("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}

static inline s128 Pack(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy, zw;
    /* matching device: pack each pair of scalar words before combining the halves. */
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (s128)__builtin_mips5900_ppacw((v4si)zw, (v4si)xy);
}

static inline s128 WithY(s128 v, f32 y)
{
    s128 lo;
    /* matching device: replace the Y word with a word interleave. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    return (s128)__builtin_mips5900_pcpyld(__builtin_mips5900_pcpyud((v2di)v, (v2di)v), (v2di)lo);
}

static inline Vec Scale(Vec v, f32 f) { return __builtin_mips5900_vmulf(15, v, f, v); }
static inline Vec Add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline Vec Sub(Vec a, Vec b) { return __builtin_mips5900_vsub(15, a, b, a); }

static inline Vec Squares(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    return __builtin_mips5900_vaddbc(15, d, d, 4, d);
}

static inline f32 Length(Vec v) { return __builtin_sqrtf(Low(Bits(Squares(v)))); }

static inline Vec Normalize(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, v, inv, v);
    return d;
}

struct Name { u8 text[0x20]; };
struct Actor { u8 pad[0x30]; Vec position; };
struct CameraWork {
    u8 pad[0x30];
    s128 eye;
    Vec target;
    u8 pad50[0x50];
    Vec focus;
    u8 padB0[0x10];
    s128 direction;
};

extern "C" {
s128 func_00108830();
Name Octaword_fromText(const char *);
Actor *entities_find_0020B130(const Name *);
s128 func_001063BC(s128);
s128 func_00106D40(s128, s128, f32);
extern f32 D_00635488;
}

/* Keeps the player between the camera and the red actor. */
extern "C" void func_004533A4(CameraWork *self)
{
    s128 player = func_00108830();
    Name name = Octaword_fromText("Red");
    Actor *actor = entities_find_0020B130(&name);
    if (!actor)
        return;
    Vec position = actor->position;
    Vec to = Add(position, Scale((Vec)func_001063BC((s128)position), -20.0f));
    self->focus = Add(self->focus, Scale(Scale(Sub(to, self->focus), 2.0f), D_00635488));
    f32 length = Length((Vec)player);
    if (length > 80.0f)
        player = Bits(Scale((Vec)player, 1.0f - (length - 80.0f) * (1.0f / 40.0f) * 0.1f));
    Vec direction = (Vec)self->direction;
    player = Bits(Add(Sub((Vec)player, Scale(direction, 45.0f)), (Vec)Pack(0.0f, 20.0f, 0.0f, 0.0f)));
    Vec look = Normalize((Vec)WithY(Bits(Sub(self->focus, (Vec)player)), 0.0f));
    self->direction = func_00106D40((s128)direction, (s128)look, 0.05f);
    Vec forward = Normalize((Vec)WithY((s128)self->direction, 0.0f));
    self->direction = Bits(forward);
    self->eye = player;
    self->target = Add(Add((Vec)player, Scale(forward, 80.0f)), (Vec)Pack(0.0f, -15.0f, 0.0f, 0.0f));
}
