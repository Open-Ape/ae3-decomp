/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector operations. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));

/* matching device: vf0 supplies the constant vector (0, 0, 0, 1). */
register Vec unit asm("vf0");

/* Layouts inferred from the plane tests and the goal and distance reads. */
struct Body { u8 pad[0x40]; s128 position; };
/* Three planes with their distance in W, and one signed value per plane; a negative one marks a plane to test. */
struct Fence {
    u8 pad[0x20];
    s128 planes[3];
    s32 sides[3];
};
/* The two actors differ only in where these four fields sit. */
struct ActorA {
    u8 pad0[0x2C];
    Body *body;
    u8 pad30[0x390 - 0x30];
    Fence fence;
    u8 pad3F0[0x780 - 0x3F0];
    s128 goal;
    u8 pad790[0x7F4 - 0x790];
    f32 reach;
};
struct ActorB {
    u8 pad0[0x20];
    Body *body;
    u8 pad24[0x370 - 0x24];
    Fence fence;
    u8 pad3D0[0x6B0 - 0x3D0];
    s128 goal;
    u8 pad6C0[0x6DC - 0x6C0];
    f32 reach;
};
template <class Actor> struct Task { s32 unk0; Actor *actor; };

extern "C" {
extern bool preference_enemy_debug, preference_hideAll;
extern s8 D_0072C6C8;
extern u8 D_0072C6E0[];
f32 Vector_dot(s128, s128);
f32 Vector_getW(s128);
void DbgDraw_construct(void *);
void DbgDraw_addMarker(void *, s128, Vec, f32);
}

static inline Vec sub(Vec a, Vec b) { return __builtin_mips5900_vsub(15, a, b, a); }
static inline Vec scale(Vec v, f32 k) { return __builtin_mips5900_vmulf(15, v, k, v); }

static inline s128 addBits(s128 a, Vec b)
{
    Vec r = __builtin_mips5900_vadd(15, (Vec)a, b, b);
    return (s128)r;
}

static inline f32 lowWord(Vec v)
{
    f32 result;
    /* matching device: extract the low word before the transfer to the FPU. */
    asm("sll %0,%1,0" : "=r"(result) : "r"(v));
    return result;
}

static inline f32 dot(Vec a, Vec b)
{
    Vec d = __builtin_mips5900_vmul(15, a, b, a);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    return lowWord(d);
}

static inline Vec normalized(Vec v)
{
    /* The squared length and the unit vector are one variable, so the result takes the length register. */
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, v, inv, d);
    return d;
}

/* Replaces the Y lane while keeping X, Z and W. */
static inline s128 withY(Vec v, f32 y)
{
    Pair xy;
    /* matching device: insert Y in the low pair in a general register. */
    asm("pextlw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(v));
    Pair zw = __builtin_mips5900_pcpyud((Pair)v, (Pair)v);
    return (s128)__builtin_mips5900_pcpyld(zw, xy);
}

/* Replaces the W lane while keeping X, Y and Z. */
static inline Vec withW(Vec v, f32 w)
{
    Words zw;
    /* matching device: pack Z with W in a general register before copying X and Y. */
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(v));
    zw = __builtin_mips5900_prot3w(zw);
    return (Vec)__builtin_mips5900_pcpyld((Pair)zw, (Pair)v);
}

static inline f32 getW(Vec v)
{
    Words zw = (Words)__builtin_mips5900_pcpyud((Pair)v, (Pair)(s128)0);
    return lowWord((Vec)__builtin_mips5900_prot3w(zw));
}

static inline Vec pack(f32 x, f32 y, f32 z, f32 w)
{
    Words xy, zw;
    /* matching device: form the two pairs in integer registers before the final vector pack. */
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (Vec)__builtin_mips5900_ppacw(zw, xy);
}

static inline bool bitSet(s32 mask, s32 i) { return mask & (1 << i); }

static inline const s128 &planeOf(const Fence &fence, s32 i) { return fence.planes[i]; }

static inline bool crossed(f32 a, f32 b)
{
    return (a < 0.0f && b >= 0.0f) || (a >= 0.0f && b < 0.0f);
}

static inline bool debugShown() { return preference_enemy_debug && !preference_hideAll; }

/* The debug-draw context, built on first use. */
static inline u8 *debugContext()
{
    if (!D_0072C6C8) {
        DbgDraw_construct(D_0072C6E0);
        D_0072C6C8 = 1;
    }
    return D_0072C6E0;
}

/* Target point at the reach distance, directly away from the goal. When the way there crosses a marked plane, the
   direction is mirrored at that plane. */
/* matching device: always_inline puts the shared body in both functions. */
template <class Actor> static inline s128 retreatPoint(Task<Actor> *task) __attribute__((always_inline));

template <class Actor> static inline s128 retreatPoint(Task<Actor> *task)
{
    Actor *self = task->actor;
    if (self->reach == 0.0f)
        return self->goal;
    s128 position = self->body->position;
    s128 away = withY(sub((Vec)position, (Vec)self->goal), 0.0f);
    s128 end = addBits(position, scale(normalized((Vec)away), self->reach));
    s128 result = end;
    const Fence *fence = &self->fence;
    s32 mask = 0;
    for (s32 i = 0; i < 3; i++)
        if (fence->sides[i] < 0)
            mask |= 1 << i;
    if (mask) {
        for (s32 i = 0; i < 3; i++) {
            if (bitSet(mask, i)) {
                s128 plane = planeOf(*fence, i);
                f32 before = dot((Vec)plane, (Vec)position) + getW((Vec)plane) + 5.0f;
                f32 after = Vector_dot(plane, end) + Vector_getW(planeOf(*fence, i)) + 5.0f;
                if (crossed(before, after)) {
                    Vec normal = withW((Vec)planeOf(*fence, i), 1.0f);
                    f32 d = dot(normal, (Vec)away);
                    Vec mirrored = normalized(sub(scale(normal, d + d), (Vec)away));
                    Vec turned = sub((Vec)position, scale(mirrored, task->actor->reach));
                    result = (s128)turned;
                    break;
                }
            }
        }
    }
    if (debugShown()) {
        u8 *context = debugContext();
        DbgDraw_addMarker(context, result, pack(1.0f, 0.0f, 0.0f, 1.0f), 1.0f);
    }
    return result;
}

/* Returns the goal at zero retreat distance, otherwise a retreat point with the direction reflected at the first
 * marked boundary found to be crossed. */
extern "C" s128 enemy_CameraMoveGuide_getTarget(Task<ActorA> *task) { return retreatPoint(task); }

/* Returns the stored goal at zero reach, otherwise a point that far away from it, with the direction reflected if the
 * route crosses a navigation edge without a neighbor. */
extern "C" s128 ShieldRobotMoveGuide_getTarget(Task<ActorB> *task) { return retreatPoint(task); }
