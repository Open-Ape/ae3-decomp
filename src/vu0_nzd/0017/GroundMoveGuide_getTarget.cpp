/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector operations of the plane tests and the reflected step. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long Pair __attribute__((mode(V2DI)));

/* matching device: vf0 supplies the constant one for the reciprocal square root. */
register Vec unit asm("vf0");

/* Layouts inferred from the plane tests, the state queries and the position updates. */
struct State;
struct StateMethods {
    u8 pad[8];
    s32 (*kind)(State *);
};
struct State { StateMethods *vt; };
struct Triangle;
struct WallSet {
    u8 pad[0x10];
    Vec plane[3];
    s32 neighbour[3];
    u8 pad4C[0x140 - 0x4C];
    Triangle *triangle;
};
struct Actor {
    u8 pad[0x4C];
    WallSet *walls;
    u8 pad50[0x74 - 0x50];
    u8 machine[4];
    State *state;
};
struct Owner {
    u8 pad[8];
    Actor *actor;
    u8 pad0C[0x544 - 0xC];
    State *state;
};
struct Self {
    void *vt;
    Owner *owner;
    Vec *point;
    u8 pad0C[4];
    f32 timer, distance;
    bool active, once;
    u8 pad1A[6];
    Vec position;
};
struct Body { u8 pad[0x40]; Vec position; };
struct Move {
    u8 pad[4];
    Body *body;
    u8 pad08[8];
    Vec target, next;
    u8 pad30[0x6C - 0x30];
    f32 speed;
};

struct DebugDraw;
extern "C" void DbgDraw_construct(DebugDraw *) throw();

/* The debug drawing context, built on first use (guard D_0072C6C8). */
struct DebugDraw {
    u8 data[0x10];
    DebugDraw() { DbgDraw_construct(this); }
};

inline DebugDraw &GetD_0072C6E0()
{
    static DebugDraw s;
    return s;
}

extern "C" {
extern bool preference_enemy_debug, preference_hideAll;
extern f32 game_pictureTime;
s32 zak_gnd_Machine_dispatch(void *, s32) throw();
Vec NavTriangle_getCorner(Triangle *, s32) throw();
Vec NavTriangle_getCentre(Triangle *) throw();
f32 Vector_getW(Vec) throw();
f32 Vector_dot(Vec, Vec) throw();
void DbgDraw_addMarker(DebugDraw *, Vec, Words, f32) throw();
}

static inline Vec add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline Vec sub(Vec a, Vec b) { return __builtin_mips5900_vsub(15, a, b, a); }
static inline Vec scale(Vec v, f32 f) { return __builtin_mips5900_vmulf(15, v, f, v); }

static inline f32 getX(Vec v)
{
    f32 x;
    /* matching device: extract the low word without a conversion. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

static inline f32 dot(Vec a, Vec b)
{
    Vec d = __builtin_mips5900_vmul(15, a, b, a);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    return getX(d);
}

static inline Vec normalize(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    d = __builtin_mips5900_vmulf(15, v, __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1)), d);
    return d;
}

static inline Vec setY(Vec v, f32 y)
{
    Words lo;
    /* matching device: interleave the new Y word with the original X. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    Pair hi = __builtin_mips5900_pcpyud((Pair)v, (Pair)v);
    return (Vec)__builtin_mips5900_pcpyld(hi, (Pair)lo);
}

static inline const Vec *at(const WallSet *walls, s32 i) { return &walls->plane[i]; }

static inline Vec setW(Vec v, f32 w)
{
    Words hi;
    /* matching device: retain XYZ and replace W. */
    asm("ppacw %0,%1,%2" : "=r"(hi) : "r"(w), "r"(v));
    hi = __builtin_mips5900_prot3w(hi);
    return (Vec)__builtin_mips5900_pcpyld((Pair)hi, (Pair)v);
}

static inline Words pack(f32 x, f32 y)
{
    Words r;
    /* matching device: pack the two scalar words directly. */
    asm("ppacw %0,%1,%2" : "=r"(r) : "r"(y), "r"(x));
    return r;
}

static inline Words vector(f32 x, f32 y, f32 z, f32 w)
{
    Words lo = pack(x, y);
    Words hi = pack(z, w);
    return __builtin_mips5900_ppacw(hi, lo);
}

static inline bool debugShown()
{
    return preference_enemy_debug && !preference_hideAll;
}

/* One bit for each edge of the triangle that has no neighbour. */
static inline s32 openEdges(const WallSet *walls)
{
    s32 mask = 0;
    for (s32 i = 0; i < 3; i++)
        if (walls->neighbour[i] < 0)
            mask |= 1 << i;
    return mask;
}

static inline s32 has(s32 mask, s32 i) { return (mask >> i) & 1; }

static inline f32 height(Vec plane, Vec p)
{
    return dot(plane, p) + Vector_getW(plane);
}

static inline s32 ask(State *const &s)
{
    /* matching device: volatile, so that the object pointer is read twice. */
    return (*(State *volatile const *)&s)->vt->kind(s);
}

static inline s32 kind(const Self *self) { return ask(self->owner->actor->state); }

static inline bool crosses(f32 a, f32 b)
{
    return (a < 0.0f && b >= 0.0f) || (a >= 0.0f && b < 0.0f);
}

/* Keeps a walker inside its triangle: returns the position to use and starts the fall when it leans on an open edge. */
extern "C" Vec GroundMoveGuide_getTarget(Self *self, Move *move)
{
    if (self->active) {
        Vec pos = move->body->position;
        WallSet *walls = self->owner->actor->walls;
        s32 open = openEdges(walls);
        if (open) {
            for (s32 i = 0; i < 3; i++) {
                if (has(open, i)) {
                    if (height(walls->plane[i], pos) < 0.0f) {
                        if (kind(self) == 11) {
                            Triangle *triangle = walls->triangle;
                            if (triangle) {
#ifdef VERSION_SCPS_15096
                                Vec a = NavTriangle_getCorner(triangle, (i + 1) % 3);
                                Vec b = NavTriangle_getCorner(triangle, (i + 2) % 3);
#else
                                Vec a = NavTriangle_getCorner(triangle, (i + 2) % 3);
                                Vec b = NavTriangle_getCorner(triangle, (i + 3) % 3);
#endif
                                Vec first;
                                /* matching device: hold both corners, which orders their loads. */
                                asm("" : "=j"(first) : "0"(a), "j"(b));
                                Vec middle = scale(add(first, b), 0.5f);
                                self->position = middle;
#ifndef VERSION_SCPS_15096
                                Vec out = sub(middle, NavTriangle_getCentre(triangle));
                                self->position = add(self->position, out);
#endif
                            }
                            *(s128 *)&move->target = *(s128 *)&self->position;
                            move->speed = 0.0f;
                            break;
                        }
                        if (kind(self) == 2 || kind(self) == 8) {
                            if (height(walls->plane[i], move->next) < 0.0f)
                                zak_gnd_Machine_dispatch(self->owner->actor->machine, 17);
                            else if ((self->timer += game_pictureTime) > 1.0f)
                                zak_gnd_Machine_dispatch(self->owner->actor->machine, 17);
                        } else if (ask(self->owner->state) != 1) {
                            zak_gnd_Machine_dispatch(self->owner->actor->machine, 17);
                        }
                        break;
                    }
                }
            }
        }
        return self->position;
    }

    if (self->distance == 0.0f) {
        Vec pos = move->body->position;
        WallSet *walls = self->owner->actor->walls;
        s32 open = openEdges(walls);
        if (open) {
            for (s32 i = 0; i < 3; i++) {
                if (has(open, i)) {
                    if (height(walls->plane[i], pos) < 0.0f && (kind(self) == 2 || kind(self) == 8)) {
                        if (height(walls->plane[i], *self->point) < 0.0f) {
                            zak_gnd_Machine_dispatch(self->owner->actor->machine, 17);
                        } else {
                            if ((self->timer += game_pictureTime) > 1.0f)
                                zak_gnd_Machine_dispatch(self->owner->actor->machine, 17);
                        }
                    }
                }
            }
        }
        return *self->point;
    }

    /* matching device: the position is kept as an integer quadword and read once through another vector type, so that
       the subtraction takes it from the general register. */
    s128 pos = (s128)move->body->position;
    Words here = (Words)pos;
    Vec flat = setY(sub((Vec)here, *self->point), 0.0f);
    /* matching device: the direction is held in vf1, and the barrier keeps the second read of the position after it. */
    register Vec heading asm("vf1") = flat;
    asm volatile("" : "+j"(heading));
    Vec base = (Vec)pos;
    /* normalize(heading), written out: a call would copy the direction once more. */
    Vec d = __builtin_mips5900_vmul(15, heading, heading, heading);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    d = __builtin_mips5900_vmulf(15, heading, __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1)), d);
    Vec end = add(base, scale(d, self->distance));
    Vec result = end;
    WallSet *walls = self->owner->actor->walls;
    s32 open = openEdges(walls);
    if (open) {
        for (s32 i = 0; i < 3; i++) {
            if (has(open, i)) {
                f32 from = height(walls->plane[i], (Vec)pos) + 5.0f;
                f32 to = Vector_dot(walls->plane[i], end) + Vector_getW(walls->plane[i]) + 5.0f;
                if (crosses(from, to)) {
                    /* matching device: fixed registers for the constant, the incoming direction and the plane. */
                    register f32 one asm("$14") = 1.0f;
                    register Vec incoming asm("vf2") = flat;
                    /* matching device: keep the incoming direction in its own register across the plane load. */
                    asm("" : "+j"(incoming));
                    register Vec plane asm("$15") = *at(walls, i);
                    Vec normal = setW(plane, one);
                    Vec bounce = normalize(sub(scale(normal, 2.0f * dot(normal, incoming)), incoming));
                    f32 length = self->distance;
                    Vec step = scale(bounce, length);
                    {
                        /* matching device: the position is subtracted from in vf2. */
                        register Vec center asm("vf2") = (Vec)pos;
                        result = sub(center, step);
                    }
                    move->speed = 0.0f;
                    /* matching device: vf2 stays taken until here, so the normalize works in vf3. */
                    asm("" : : "j"(incoming));
                    move->target = result;
                    break;
                }
            }
        }
    }
    if (debugShown()) {
        DebugDraw &draw = GetD_0072C6E0();
        DbgDraw_addMarker(&draw, result, vector(1.0f, 0.0f, 0.0f, 1.0f), 1.0f);
    }
    if (self->once)
        self->distance = 0.0f;
    return result;
}
