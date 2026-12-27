/* matching device: -mvu0-use-vf1-vf31 enables the EE vector operations. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long Pair __attribute__((mode(V2DI)));

/* matching device: vf0 supplies the constant vector (0, 0, 0, 1). */
register Vec unit asm("vf0");

static inline Vec add(Vec a, Vec b)
{
    return __builtin_mips5900_vadd(15, a, b, a);
}

static inline Vec sub(Vec a, Vec b)
{
    return __builtin_mips5900_vsub(15, a, b, a);
}

static inline Vec scale(Vec v, f32 f)
{
    return __builtin_mips5900_vmulf(15, v, f, v);
}

static inline Vec dot3(Vec a, Vec b)
{
    Vec d = __builtin_mips5900_vmul(15, a, b, a);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    return __builtin_mips5900_vaddbc(15, d, d, 4, d);
}

static inline Vec normalize(Vec v)
{
    Vec d = dot3(v, v);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    return scale(v, inv);
}

static inline f32 getX(Vec v)
{
    f32 x;
    /* matching device: extract the low word without a conversion. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

static inline f32 getY(Vec v)
{
    return getX((Vec)__builtin_mips5900_prot3w((Words)v));
}

static inline Vec setY(Vec v, f32 y)
{
    Words lo;
    /* matching device: interleave the new Y word with the original X. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    Pair hi = __builtin_mips5900_pcpyud((Pair)v, (Pair)v);
    return (Vec)__builtin_mips5900_pcpyld(hi, (Pair)lo);
}

/* Layout inferred from the query results, contact stride and vector updates. */
struct Hit {
    Vec point, normal;
    s32 fields[3];
    u8 hit;
};

struct Contact {
    u8 pad[0x30];
    Vec normal;
    u8 pad40[0x10];
};

struct Contacts {
    Contact *items;
    s32 count;
};

static inline u128 setPackedY(u128 v, f32 y)
{
    Words lo;
    /* matching device: keep the packed value in a general register for the Y insert. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    Pair hi = __builtin_mips5900_pcpyud((Pair)v, (Pair)v);
    return (u128)__builtin_mips5900_pcpyld(hi, (Pair)lo);
}

struct Actor {
    u8 pad[0x10];
    f32 time, duration;
    u8 pad18[8];
    union { Vec position; u128 packedPosition; };
    Vec target, start;
    f32 heightTime, heightDuration;
    u8 pad58[4];
    f32 height, targetHeight, startHeight;
    u8 pad68[0x474 - 0x68];
    u8 flags;
    u8 pad475[0x790 - 0x475];
    u128 motion;
    Vec normal;
    u8 pad7B0[0x850 - 0x7B0];
    u8 low, crouched;
};

extern "C" {
void playerDebug_addCapsule(s32, Vec, u128, u8, f32);
void LineHit_constructThick(Hit *, Vec, u128, s32, s32, u8, f32);
void NearWalls_construct(Contacts *, Vec, s32, s32, u8, f32);
Vec Vector_withHeight(Vec, f32);
f32 simd_getY(Vec);
void PlayerBody_countStepFrames(Actor *, s32);
}

extern "C" void PlayerBody_collideWithWalls(Actor *self)
{
    f32 heights[2];
    heights[0] = 11.5f;
    heights[1] = 9.009999275f;

    /* matching device: order the two quadword reads among the height stores. */
    u128 pos = setPackedY(*(volatile u128 *)&self->packedPosition, self->height);
    u128 motion;
    {
        /* matching device: read motion after position. */
        u128 v = *(volatile u128 *)&self->motion;
        Words lo;
        /* matching device: hold the upper half in t3 across the lane insert. */
        register Pair hi asm("t3") = __builtin_mips5900_pcpyud((Pair)v, (Pair)v);
        /* matching device: preserve the assigned register through the insert. */
        asm("" : "+r"(hi));
        /* matching device: clear only the Y component. */
        asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(0.0f), "r"(v));
        motion = (u128)__builtin_mips5900_pcpyld(hi, (Pair)lo);
    }

    s32 low = 0;
    /* matching device: the separate branches retain the two byte reads. */
    if (!self->low) {
        if (!self->crouched)
            goto checkMotion;
    }
    low = 1;

checkMotion:
    s32 blocked = 0;
    u128 sum = 0;
    for (s32 i = 0; i < 2; ++i) {
        Vec from = add((Vec)pos, (Vec)setPackedY(0, heights[low ? 1 : i]));
        Vec next = from;
        /* matching device: reload the radius directly into the argument register for each query. */
        register f32 radius asm("$f12") = 5.0f;
        playerDebug_addCapsule(4, from, (u128)__builtin_mips5900_vadd(15, from, (Vec)motion, (Vec)motion), 0, radius);

        Hit hit;
        radius = 5.0f;
        LineHit_constructThick(&hit, from, (u128)__builtin_mips5900_vadd(15, from, (Vec)motion, (Vec)motion), 0, 0, 0, radius);
        /* matching device: reserve s1 here so the adjusted point stays in s0. */
        asm("" ::: "s1");
        if (hit.hit) {
            Contacts contacts;
            radius = 5.0f;
            NearWalls_construct(&contacts, add(hit.point, scale(hit.normal, 0.01f)), 0, 0, 0, radius);

            Vec delta = setY(sub(hit.point, from), 0.0f);
            f32 limit = 4.799999714f;
            f32 distance = __builtin_sqrtf(getX(dot3(delta, delta)));
            s32 near = distance < limit;
            if (!near) {
                for (s32 j = 0; j < contacts.count; ++j) {
                    Vec n = contacts.items[j].normal;
                    f32 depth = getX(dot3(sub(sub(unit, unit), (Vec)motion), n));
                    if (depth > 0.0f) {
                        sum = (u128)__builtin_mips5900_vadd(15, (Vec)sum, scale(n, depth), (Vec)sum);
                        motion = (u128)__builtin_mips5900_vadd(
                            15, (Vec)motion, scale(setY(n, 0.0f), depth), (Vec)motion);
                        blocked = 1;
                    }
                }
            } else if (contacts.count) {
                u128 normal = 0;
                for (s32 j = 0; j < contacts.count; ++j)
                    normal = (u128)__builtin_mips5900_vadd(15, (Vec)normal, contacts.items[j].normal, (Vec)normal);
                Vec dir = normalize((Vec)setPackedY(normal, 0.0f));
                /* matching device: add into vf1 before moving the point back to s0. */
                register Vec end asm("vf1") = add(from, scale(dir, limit - distance));
                /* matching device: keep the sum in vf1 before the transfer. */
                asm("" : "+j"(end));
                next = end;
                blocked = 1;
            }
            delete[] contacts.items;
        }
        next = setY(next, getY((Vec)pos));
        pos = (u128)next;
    }

    Vec flat = Vector_withHeight((Vec)pos, 0.0f);
    self->target = self->start = self->position = flat;
    self->time = self->duration = 0.0f;
    f32 height = simd_getY((Vec)pos);
    self->targetHeight = self->startHeight = self->height = height;
    self->heightTime = self->heightDuration = 0.0f;
    self->motion = setPackedY(motion, getY((Vec)self->motion));
    if (blocked) {
        self->flags |= 8;
        self->normal = normalize((Vec)sum);
    }
    PlayerBody_countStepFrames(self, blocked);
}
