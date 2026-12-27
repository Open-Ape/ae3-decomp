// BreakableEntity_createFragment: creates a sparkle effect for a name and places it by the owner's current mode: a growing column, the
// owner's own position with two random speeds, or a point ten units above it. Names are inferred from use.
/* matching device: -mvu0-use-vf1-vf31 and -fforce-addr for the point offsets and direct mode loads. */
#include "common.h"
#include "name_compare.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));

typedef s128 Bits;
struct Vec4 {
    Bits q;
    Vec4() {}
    Vec4(Bits bits) { q = bits; }
};

static inline Vec4 operator+(const Vec4 &a, const Vec4 &b)
{
    Vec o;
    o = __builtin_mips5900_vadd(15, (Vec)a.q, (Vec)b.q, o);
    return Vec4((Bits)o);
}
static inline Vec4 operator-(const Vec4 &a, const Vec4 &b)
{
    Vec o;
    o = __builtin_mips5900_vsub(15, (Vec)a.q, (Vec)b.q, o);
    return Vec4((Bits)o);
}
static inline Vec4 operator*(const Vec4 &a, f32 s)
{
    Vec o;
    o = __builtin_mips5900_vmulf(15, (Vec)a.q, s, o);
    return Vec4((Bits)o);
}
static inline Vec4 operator*(const Vec4 &a, const Vec4 &b)
{
    Vec o;
    o = __builtin_mips5900_vmul(15, (Vec)a.q, (Vec)b.q, o);
    return Vec4((Bits)o);
}
static inline Vec4 Make(f32 x, f32 y, f32 z, f32 w) { return Vec4((Bits)m2c_ee_vec4_bits(x, y, z, w)); }

/* Names occupy two quadwords. */
struct Name {
    s128 lo, hi;
    bool operator==(const Name &rhs) const { return sameName(lo, rhs.lo) && sameName(hi, rhs.hi); }
};

/* Layout inferred from the object constructor and the two point updates. */
struct Point {
    Vec4 position;
    Vec4 velocity;
    Vec4 data;
};
struct Model;
struct Effect {
    u8 pad0[0x30];
    Name key;
    u8 pad50[8];
    f32 duration;
    s32 index;
    Point points[2];
    /* matching device: reload the model pointer on each use. */
    Model *volatile model;
    u8 padC4[0x1C];
};
struct Owner {
    u8 pad0[0x300];
    Name mode;
    u8 pad320[0x3F0 - 0x320];
    Name key;
    u8 pad410[0x490 - 0x410];
    Vec4 position;
    u8 pad4A0[0xA74 - 0x4A0];
    s32 count;
};

extern "C" {
extern const Name D_00716540, D_00716560, D_00716580, D_007165A0;
extern u8 gameRandom[];
Effect *_Znwj(u32);
void BreakableFragment_construct(Effect *, const Name &, s32, const Name &);
void screenGhost_start(f32, f32);
s128 randomDirectionInSpace();
f32 Random_nextFloat(void *);
void EntityOwnedEffectList_add(void *, Effect *);
}

static inline void place(Effect *effect, Vec4 at)
{
    if (effect->model) {
        Vec r = (Vec)randomDirectionInSpace();
        f32 k = 0.5f;
        Vec h = __builtin_mips5900_vmulf(15, r, k, r);
        /* matching device: keep the product in a register of its own, apart from both inputs. */
        asm("" : "+j"(h) : "j"(r), "j"(k));
        Vec center = (Vec)at.q;
        /* matching device: the two end points use separate copies of the half step. */
        Vec m;
        asm("vmove.xyzw %0,%1" : "=j"(m) : "j"(h));
        h = __builtin_mips5900_vadd(15, center, h, h);
        m = __builtin_mips5900_vsub(15, center, m, m);
        effect->points[1].position = Vec4((Bits)h);
        effect->points[0].position = Vec4((Bits)m);
        effect->points[1].position = Vec4((Bits)m) + Vec4((Bits)randomDirectionInSpace()) * 10.0f;
    }
}

/* As place(), written so the difference takes the register of the center. */
static inline void placeAtCenter(Effect *effect, Vec4 at)
{
    if (effect->model) {
        Vec r = (Vec)randomDirectionInSpace();
        f32 k = 0.5f;
        Vec center = (Vec)at.q;
        /* matching device: keep the product in vf3, apart from both inputs. */
        register Vec h asm("vf3") = __builtin_mips5900_vmulf(15, r, k, r);
        asm("" : "+j"(h) : "j"(r), "j"(k));
        /* matching device: the two end points use separate copies of the half step. */
        Vec m;
        asm("vmove.xyzw %0,%1" : "=j"(m) : "j"(h));
        h = __builtin_mips5900_vadd(15, center, h, h);
        Vec a = __builtin_mips5900_vsub(15, center, m, m);
        effect->points[1].position = Vec4((Bits)h);
        effect->points[0].position = Vec4((Bits)a);
        effect->points[1].position = Vec4((Bits)a) + Vec4((Bits)randomDirectionInSpace()) * 10.0f;
    }
}

extern "C" void BreakableEntity_createFragment(Owner *self, void *list, const Name &name, s32 index)
{
    Name source;
    source.lo = name.lo;
    source.hi = name.hi;
    Effect *effect = _Znwj(sizeof(Effect));
    {
        Name key = self->key;
        BreakableFragment_construct(effect, source, index, key);
    }

    Name first;
    first = D_00716540;
    if (self->mode == first) {
        if (!self->count)
            screenGhost_start(0.5f, 0.7f);
        Name key;
        key = D_00716560;
        effect->key.lo = key.lo;
        Vec4 at((Bits)*(const Vec *)&self->position);
        effect->key.hi = key.hi;
        /* matching device: the offset is held in s1 across the random call. */
        register s128 off asm("s1") = Make(0.0f, self->count * 7.0f + 6.0f, 0.0f, 0.0f).q;
        asm("" : "+r"(off));
        Vec4 random = Vec4((Bits)randomDirectionInSpace());
        Vec4 spread = Make(1.3f, 0.0f, 1.2f, 1.0f);
        /* matching device: integer copies reload the operands of the sum from general registers. */
        Words a = (Words)at.q, b = (Words)off;
        Vec c = __builtin_mips5900_vadd(15, (Vec)a, (Vec)b, (Vec)a);
        place(effect, Vec4((Bits)c) + random * spread);
    } else {
        Name second;
        second = D_00716580;
        if (self->mode == second) {
            Vec4 center((Bits)*(const Vec *)&self->position);
            Name key = D_007165A0;
            /* matching device: the volatile store keeps the model load after it. */
            *(volatile s128 *)&effect->key.lo = key.lo;
            effect->key.hi = key.hi;
            placeAtCenter(effect, center);
            if (effect->model)
                effect->duration = 5.0f;
            for (s32 i = 0; i < 2; ++i) {
                f32 y = 2.0f;
                f32 x = Random_nextFloat(gameRandom) * 0.3f;
                f32 z = Random_nextFloat(gameRandom) * 0.3f;
                effect->points[i].velocity = Make(x, y, z, 0.0f);
            }
        } else {
            Vec4 pos = self->position + Make(0.0f, 10.0f, 0.0f, 0.0f);
            place(effect, pos + Vec4((Bits)randomDirectionInSpace()) * 3.0f);
        }
    }
    EntityOwnedEffectList_add(list, effect);
    ++self->count;
}
