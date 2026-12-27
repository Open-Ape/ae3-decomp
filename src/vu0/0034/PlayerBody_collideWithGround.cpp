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
    s32 fields[2], index;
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

static inline u128 pack(f32 x, f32 y)
{
    u128 r;
    /* matching device: pack the two scalar words directly. */
    asm("ppacw %0,%1,%2" : "=r"(r) : "r"(y), "r"(x));
    return r;
}

static inline Vec vertical(f32 y)
{
    u128 hi = pack(0.0f, 0.0f);
    u128 lo = pack(0.0f, y);
    return (Vec)__builtin_mips5900_ppacw((Words)hi, (Words)lo);
}

static inline Vec makePoint(Vec v, f32 w = 1.0f)
{
    Words hi;
    /* matching device: retain xyz and set w to one. */
    asm("ppacw %0,%1,%2" : "=r"(hi) : "r"(w), "r"(v));
    hi = __builtin_mips5900_prot3w(hi);
    return (Vec)__builtin_mips5900_pcpyld((Pair)hi, (Pair)v);
}

static inline f32 getW(Vec v)
{
    return getY((Vec)__builtin_mips5900_pcpyud((Pair)v, (Pair)(__int128_t)0));
}

struct Mover {
    u8 pad[0x20];
    Vec pos;
    u8 pad30[0x20];
    f32 heightTime, heightDuration;
    u8 pad58[4];
    f32 height, targetHeight, startHeight;
    u8 pad68[0xE0 - 0x68];
    Vec facing;
    u8 padF0[0x240 - 0xF0];
    f32 speedTime, speedDuration;
    u8 pad248[4];
    f32 speed, targetSpeed, startSpeed;
    u8 pad258[0x300 - 0x258];
    Vec ground, origin, normal;
    f32 gap;
    s32 material, previous;
    void *surface;
    u8 pad340[0x474 - 0x340];
    u8 flags;
    u8 pad475[0x48C - 0x475];
    s32 options;
    u8 pad490[0x790 - 0x490];
    Vec motion;
    u8 pad7A0[0x84C - 0x7A0];
    s32 mode;
    u8 pad850[0x911 - 0x850];
    u8 deep;

    Vec position() const { return setY(pos, height); }
};

extern "C" {
extern const f32 D_007112E0, D_007112E4, D_007112E8, D_007112EC;
s32 PlayerBody_isInAir(Mover *);
void playerDebug_addCapsule(s32, Vec, Vec, u8, f32);
void LineHit_constructThick(Hit *, Vec, Vec, s32, s32, u8, f32);
void NearWalls_construct(Contacts *, Vec, s32, s32, u8, f32);
void LineHit_construct(Hit *, Vec, u128, s32, s32, u8);
s32 WallHit_getFlags(Hit *);
void *getWallAttribute(s32);
void PlayerBody_leaveGround(Mover *, s32);
void PlayerBody_slowDown(Mover *, f32);
void PlayerBody_moveInAir(Mover *);
}

extern "C" void PlayerBody_collideWithGround(Mover *self)
{
    f32 clearance = !PlayerBody_isInAir(self) ? D_007112E0 : D_007112E4;
    f32 radius = 1.0f;
    Vec first = add(self->position(), scale(self->facing, radius));
    u128 base = (u128)__builtin_mips5900_vadd(15, first, vertical(getY(self->motion)), first);
    Vec top = add((Vec)base, vertical(15.25f));
    Vec bottom = add((Vec)base, vertical(clearance + radius));

    Hit ground;
    s32 supported = 0;
    LineHit_constructThick(&ground, top, bottom, 0, 0, 0, radius);
    playerDebug_addCapsule(5, top, bottom, 0, radius);
    if (ground.hit) {
        Contacts contacts;
        Vec up = vertical(radius);
        NearWalls_construct(&contacts, add(ground.point, vertical(0.01f)), 0, 0, 0, radius);
        for (s32 i = 0; i < contacts.count; ++i) {
            if (getX(dot3(contacts.items[i].normal, up)) > 0.0f) {
                supported = 1;
                break;
            }
        }
        delete[] contacts.items;
    }

    if (getY(self->motion) > 0.0f) {
        Hit ceiling;
        LineHit_construct(&ceiling, bottom,
                      (u128)__builtin_mips5900_vadd(15, (Vec)base, vertical(17.0f), (Vec)base), 0, 0, 0);
        if (!supported && ceiling.hit) {
            if (PlayerBody_isInAir(self)) {
                self->targetSpeed = self->startSpeed = self->speed = 0.0f;
                self->speedTime = self->speedDuration = 0.0f;
                self->motion = setY(self->motion, 0.0f);
            }
            self->flags |= 0x10;
        }
    }

    if (supported) {
        f32 dy = getY(self->motion);
        if (dy <= 0.0f) {
            if (!(WallHit_getFlags(&ground) & 1)) {
                /* matching device: clear the duration before the time. */
                *(volatile f32 *)&self->heightDuration = 0.0f;
                self->heightTime = 0.0f;
                Words rotated = __builtin_mips5900_prot3w((Words)ground.point);
                f32 y;
                /* matching device: finish both timer stores before extracting Y. */
                asm("sll %0,%1,0" : "=r"(y) : "r"(rotated), "m"(self->heightTime), "m"(self->heightDuration));
                self->targetHeight = self->startHeight = self->height = y;
                if (dy < 0.0f)
                    self->flags |= 1;
            }
            Vec current = self->position();
            Vec hit = ground.point;
            /* matching device: clear the gap immediately after computing the current position. */
            asm("sw $0,%0" : "=m"(self->gap) : "r"(current));
            f32 w;
            /* matching device: load the shared W value (1.0f) after the gap store. */
            asm("lui %0,0x3f80" : "=r"(w) : "m"(self->gap));
            self->ground = makePoint(hit, w);
            self->origin = makePoint(current, w);
            *(u128 *)&self->normal = *(u128 *)&ground.normal;
            s32 type = WallHit_getFlags(&ground);
            self->previous = self->material;
            self->material = type;
            self->surface = getWallAttribute(ground.index);
        }
    } else {
        f32 drop = self->deep ? D_007112EC : D_007112E8;
        Vec down = vertical(drop);
        Vec pos = self->position();
        Vec end = add(pos, down);
        /* matching device: use t3 for the vertical offset to free t7 for the packed pair. */
        register f32 one asm("t3") = 1.0f;
        Words zero = (Words)pack(0.0f, 0.0f);
        Words low;
        /* matching device: pack the low pair directly from the pinned scalar. */
        asm("ppacw %0,%1,%2" : "=r"(low) : "r"(one), "r"(0.0f));
        Vec up = (Vec)__builtin_mips5900_ppacw(zero, low);
        Hit probe;
        LineHit_construct(&probe, add(pos, up), (u128)end, 0, 0, 0);
        /* These two masked operations define all four lanes. */
        Vec normal;
        normal = __builtin_mips5900_vsub(13, unit, unit, normal);
        normal = __builtin_mips5900_vaddbc(2, unit, unit, 8, normal);
        Vec point;
        s32 flag = probe.hit;
        /* matching device: test the loaded byte directly and mask it only on the second test. */
        asm("" : "+r"(flag));
        if (flag) {
            point = probe.point;
            normal = probe.normal;
        } else {
            s32 lower = getY(end) < getY(self->ground);
            if ((u8)lower)
                point = end;
            else
                point = setY(end, getY(self->ground));
        }
        self->ground = makePoint(point);
        self->normal = normal;
        self->gap = getY(sub(self->position(), point));
        self->previous = self->material;
        self->material = 0;
        self->surface = 0;
        if (!(self->options & 0x20)) {
            if ((self->mode == 0 || self->mode == 5) && (!(u8)flag || getW(probe.point) * -40.0f < -15.0f)) {
                self->flags |= 2;
            } else if (!self->mode) {
                PlayerBody_leaveGround(self, 5);
                PlayerBody_slowDown(self, 0.7f);
                f32 speed = self->speed + -24.0f;
                self->targetSpeed = self->startSpeed = self->speed = speed;
                self->speedDuration = 0.0f;
                self->speedTime = 0.0f;
            } else {
                PlayerBody_moveInAir(self);
            }
        }
    }
}
