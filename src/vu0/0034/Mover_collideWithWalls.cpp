/* Moves an actor by one step, slides the step along walls and pushes the actor out of a wall it stands in. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long Pair __attribute__((mode(V2DI)));

/* matching device: vf0 supplies the constant vector (0, 0, 0, 1). */
register Vec unit asm("vf0");

static inline Vec add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline Vec sub(Vec a, Vec b) { return __builtin_mips5900_vsub(15, a, b, a); }
static inline Vec scale(Vec v, f32 f) { return __builtin_mips5900_vmulf(15, v, f, v); }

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

static inline f32 getY(Vec v) { return getX((Vec)__builtin_mips5900_prot3w((Words)v)); }

static inline Vec setY(Vec v, f32 y)
{
    Words lo;
    /* matching device: interleave the new Y word with the original X. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    Pair hi = __builtin_mips5900_pcpyud((Pair)v, (Pair)v);
    return (Vec)__builtin_mips5900_pcpyld(hi, (Pair)lo);
}

static inline u128 setPackedY(u128 v, f32 y)
{
    Words lo;
    /* matching device: keep the packed value in a general register for the Y insert. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    Pair hi = __builtin_mips5900_pcpyud((Pair)v, (Pair)v);
    return (u128)__builtin_mips5900_pcpyld(hi, (Pair)lo);
}

static inline f32 root(f32 x)
{
    f32 r;
    /* matching device: the game's square root helper with its two latency slots. */
    asm("nop\n\tnop\n\tsqrt.s %0,%1" : "=f"(r) : "f"(x));
    return r;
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

/* The position track inside an actor. */
struct Place {
    f32 time, duration;
    u8 pad8[8];
    u128 position, target, start;
    f32 heightTime, heightDuration;
    u8 pad48[4];
    f32 height, targetHeight, startHeight;
};

extern "C" {
/* matching device: the vectors are declared as float vectors; the definition takes them as u128. */
void playerDebug_addCapsule(s32, Vec, Vec, u8, f32);
void LineHit_constructThick(Hit *, Vec, Vec, s32, s32, u8, f32);
void NearWalls_construct(Contacts *, Vec, s32, s32, u8, f32);
f32 simd_getY(Vec);
}

/* Returns whether a wall changed the step or the place. */
extern "C" s32 Mover_collideWithWalls(Place *self, u128 *step, Vec offset, f32 radius)
{
    s32 blocked = 0;
    u128 position = setPackedY(self->position, self->height);
    u128 motion = setPackedY(*step, 0.0f);
    /* matching device: the wall query point and the next place share one variable. */
    Vec point;
    u128 packed;
    Vec last;
    for (s32 i = 0; i < 1; ++i) {
        Vec from = add((Vec)position, offset);
        Vec next = from;
        playerDebug_addCapsule(4, from, add(from, (Vec)motion), 0, radius);

        Hit hit;
        LineHit_constructThick(&hit, from, add(from, (Vec)motion), 0, 0, 0, radius);
        /* matching device: reserve s1 here so the adjusted point stays in s0. */
        asm("" ::: "s1");
        if (hit.hit) {
            Contacts contacts;
            /* matching device: form the query point in vf1 before the argument move. */
            register Vec sum asm("vf1") = add(hit.point, scale(hit.normal, 0.01f));
            /* matching device: keep the sum in vf1 before the transfer. */
            asm("" : "+j"(sum));
            point = sum;
            NearWalls_construct(&contacts, point, 0, 0, 0, radius);

            Vec delta = setY(sub(hit.point, from), 0.0f);
            f32 distance = root(getX(dot3(delta, delta)));
            bool near = distance < radius;
            if (!near) {
                for (s32 j = 0; j < contacts.count; ++j) {
                    Vec n = contacts.items[j].normal;
                    f32 depth = getX(dot3(sub(sub(unit, unit), (Vec)motion), n));
                    if (depth > 0.0f) {
                        motion = (u128)__builtin_mips5900_vadd(15, (Vec)motion, scale(setY(n, 0.0f), depth), (Vec)motion);
                        blocked = 1;
                    }
                }
            } else if (contacts.count) {
                u128 normal = 0;
                for (s32 j = 0; j < contacts.count; ++j)
                    normal = (u128)__builtin_mips5900_vadd(15, (Vec)normal, contacts.items[j].normal, (Vec)normal);
                Vec direction = normalize((Vec)setPackedY(normal, 0.0f));
                /* matching device: add into vf1 before moving the point back to s0. */
                register Vec end asm("vf1") = add(from, scale(direction, radius - distance));
                /* matching device: keep the sum in vf1 before the transfer. */
                asm("" : "+j"(end));
                next = end;
                blocked = 1;
            }
            delete[] contacts.items;
        }
        point = setY(next, getY((Vec)position));
        /* matching device: the packed copy keeps the height argument separate from the place. */
        packed = (u128)point;
        position = packed;
        last = (Vec)packed;
    }

    self->target = self->start = self->position = setPackedY(position, 0.0f);
    self->time = self->duration = 0.0f;
    f32 height = simd_getY(last);
    self->targetHeight = self->startHeight = self->height = height;
    self->heightTime = self->heightDuration = 0.0f;
    *step = setPackedY(motion, getY((Vec)*step));
    return blocked;
}
