#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));

/* matching device: vf0 supplies the constant vector (0, 0, 0, 1). */
register Vec unit asm("vf0");

static inline f32 GetX(s128 v)
{
    f32 x;
    /* matching device: extract the low vector word with EE sign extension. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

static inline f32 GetX(Vec v)
{
    f32 x;
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

static inline f32 GetY(s128 v) { return GetX(m2c_ee_prot3w(v)); }

static inline s128 SetY(s128 v, f32 y)
{
    s128 lo;
    /* matching device: insert the scalar into y while preserving x. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), lo);
}

/* The compiler needs a named value when a vector is read as 128 bits. */
static inline s128 Q(Vec v) { return (s128)v; }
static inline s128 Add(s128 a, s128 b) { return Q(__builtin_mips5900_vadd(15, (Vec)a, (Vec)b, (Vec)a)); }
static inline s128 Sub(s128 a, s128 b) { return Q(__builtin_mips5900_vsub(15, (Vec)a, (Vec)b, (Vec)a)); }
static inline s128 Scale(s128 v, f32 f) { return Q(__builtin_mips5900_vmulf(15, (Vec)v, f, (Vec)v)); }

static inline Vec Dot(s128 a, s128 b)
{
    Vec v = __builtin_mips5900_vmul(15, (Vec)a, (Vec)b, (Vec)a);
    v = __builtin_mips5900_vaddbc(11, v, v, 2, v);
    v = __builtin_mips5900_vaddbc(15, v, v, 4, v); return v;
}

static inline s128 Normalize(s128 v)
{
    f32 inverse = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, Dot(v, v), 1));
    return Q(__builtin_mips5900_vmulf(15, (Vec)v, inverse, (Vec)v));
}

static inline Vec Up(void)
{
    Vec v;
    /* matching device: supply a VU destination. The two masks overwrite all four lanes. */
    asm("" : "=j"(v));
    v = __builtin_mips5900_vsub(13, unit, unit, v);
    return __builtin_mips5900_vaddbc(2, unit, unit, 8, v);
}

static inline f32 Min(f32 a, f32 b)
{
    f32 result;
    /* matching device: use the EE floating-point minimum. */
    asm("min.s %0,%1,%2" : "=f"(result) : "f"(a), "f"(b));
    return result;
}

struct Hit { s32 object, part; };
struct Hits { Hit *items; s32 count; s32 pad[2]; };

struct Contact {
    u8 pad00[0x30];
    s128 normal;
    s32 index;
    u8 pad44[0xC];
};
struct Contacts { Contact *items; s32 count; s32 pad[2]; };

struct Sphere { s128 center; f32 radius; };
struct Node { u8 pad00[0x30]; s128 position; };

/* A moving sphere that reports what it touches; the names are inferred from the calls. */
struct Probe {
    virtual void f0();
    virtual s32 touch(s32 object, s32 part);
    virtual s32 accepts(s32 object);
    virtual void land(s128 point, s128 normal, void *surface);
    u8 pad04[0xC];
    Node *node;
    u8 pad14[8];
    s32 flags;
    s32 touched;
    Sphere *now;
    Sphere *before;
};

extern "C" {
void FoundObjects_constructInCapsule(Hits *, s128, s128, f32, void *, s32);
void NearWalls_construct(Contacts *, s128, s32, s32, s32, f32);
void *getWallAttribute(s32);
void EntityHitList_destruct(Hits *);

/* Tests the swept sphere against objects, then against surfaces that are not floors. */
void GadgetHit_sweep(Probe *self)
{
    {
        Hits hits;
        /* matching device: read the radius and the old center first for the argument order. */
        f32 radius = self->now->radius;
        s128 last = self->before->center;
        FoundObjects_constructInCapsule(&hits, self->now->center, last, radius, 0, 4);
        for (s32 i = 0; i < hits.count; i++) {
            s32 object = hits.items[i].object;
            if ((u8)self->accepts(object) && (u8)self->touch(object, hits.items[i].part)) {
                self->touched++;
                break;
            }
        }
        EntityHitList_destruct(&hits);
    }

    if (self->touched == 0 && !(self->flags & 2)) {
        s128 middle = Add(Scale(self->now->center, 0.5f), Scale(self->before->center, 0.5f));
        s128 offset = SetY(Sub(middle, self->node->position), 0.0f);
        s128 point = Sub(middle, Scale(offset, 0.5f));
        s128 direction = Normalize(offset);
        Contacts contacts;
        NearWalls_construct(&contacts, point, 0, 2, 0, Min(self->now->radius, 4.0f));
        s128 normal = Q(Up());
        void *surface = 0;
        bool found = false;
        for (s32 i = 0; i < contacts.count; i++) {
            /* matching device: the scaled index is the first operand of the address. */
            Contact *contact = (Contact *)(i * (s32)sizeof(Contact) + (s32)contacts.items);
            s128 n = contact->normal;
            if (GetY(n) < 0.70710701f && GetX(Dot(n, direction)) < 0.0f) {
                normal = n;
                surface = getWallAttribute(contact->index);
                found = true;
                break;
            }
        }
        if (found)
            self->land(point, normal, surface);
        if (contacts.items)
            delete[] contacts.items;
    }
}
}
