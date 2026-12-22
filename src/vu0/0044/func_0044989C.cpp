#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 enables the vector operations and the unit in vf0. */
typedef float Vec __attribute__((vector_size(16)));
register Vec unit asm("vf0");

struct Point;
/* The index is not const: a const field never conflicts with a store, and the game keeps that order. */
struct Lane {
    Point &p;
    s32 index;
    Lane(Point &p, s32 i) : p(p), index(i) {}
    operator f32() const;
};
struct Point {
    s128 q;
    Lane operator[](s32 i) { return Lane(*this, i); }
};

inline Lane::operator f32() const
{
    s128 t;
    /* matching device: keep the shift latency before extracting a lane. */
    asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(index * 4), "r"(p.q));
    f32 f;
    /* matching device: read the low word as a scalar. */
    asm("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}

struct Matrix { s128 row[4]; };
struct Curve {
    Matrix basis[2];
    s128 point, tangent;
    void *coeff;
    f32 t;
    s32 flags, closed;
    Curve(s128 start, s128 center, s128 end);
};
struct Cell { s32 x, z; };
struct Node { u8 pad[0x10]; s32 exits[4]; };

/* Field names follow the position sample and the grid direction choices. */
struct Grid {
#ifdef VERSION_SCPS_15096
    u8 pad00[0x130];
#else
    u8 pad00[0x140];
#endif
    s128 position;
#ifdef VERSION_SCPS_15096
    u8 pad150[0x34];
#else
    u8 pad150[0x60];
#endif
    Cell previous, current;
    Point front, next, back;
    u8 pad1F0[0x2090-0x1F0];
    Curve curve;
};

extern "C" {
extern Point D_006301E0[];
s32 func_001044D0();
s32 func_00105C74(s32, s32, f32);
s32 func_001C55B4(void **, s32);
f32 func_00105A18(s32, s32);
s128 func_004493EC(Grid *, u8);
s128 func_0044BD3C(f32, f32, f32, f32);
void func_00441F40(Matrix *);
void func_0036F5F4(Curve *, s128, s128, s128, s32);
Node *func_001044FC(s32, s32, s32, s32);
s32 func_00105B30(s32 *, s32);
s128 func_00108830();
}

inline Curve::Curve(s128 start, s128 center, s128 end)
{
    func_00441F40(&basis[0]);
    func_00441F40(&basis[1]);
    func_0036F5F4(this, start, center, end, 0);
}

static inline f32 sample(s32 i)
{
    return func_00105A18(func_001C55B4((void **)func_001044D0(), 2) + 0x24, i);
}

static inline Vec sub(Vec a, Vec b)
{
    return __builtin_mips5900_vsub(15, a, b, a);
}

static inline Vec negate(Vec v)
{
    Vec zero = __builtin_mips5900_vsub(15, unit, unit, unit);
    return __builtin_mips5900_vsub(15, zero, v, zero);
}

/* Runs the current curve backwards: swaps its ends, mirrors the progress and flips both directions. */
static inline void reverse(Grid *p)
{
    f32 t = p->curve.t;
    Curve *dest = &p->curve;
    s128 start = func_004493EC(p, 1);
    f32 x = sample(p->current.x);
    x = (x + sample(p->current.x + 1)) * 0.5f;
    f32 z = sample(p->current.z);
    z = (z + sample(p->current.z + 1)) * 0.5f;
    s128 center = func_0044BD3C(x, 0, z, 0);
    s128 end = func_004493EC(p, 0);
    *dest = Curve(start, center, end);
    p->curve.t = 1.0f - t;
    p->curve.flags = 0;
    Vec b = (Vec)p->back.q;
    Vec a = (Vec)p->front.q;
    Vec back = negate(a);
    Vec front = negate(b);
    p->back.q = (s128)back;
    p->front.q = (s128)front;
}

static inline f32 absolute(f32 v)
{
    /* matching device: schedule each absolute value before the integer conversion. */
    asm("abs.s %0,%1" : "=f"(v) : "f"(v));
    return v;
}

extern "C" void func_0044989C(Grid *p)
{
    Point position, target;
    position.q = p->position;
    f32 px = position[0];
    s32 x = func_00105C74(func_001044D0(), 2, px);
    f32 pz = position[2];
    s32 z = func_00105C74(func_001044D0(), 3, pz);
    p->previous.x = p->current.x - (s32)p->front[0];
    p->previous.z = p->current.z - (s32)p->front[2];
    u8 oddX = bool(x & 1);
    u8 oddZ = bool(z & 1);
    if (!oddX && !oddZ)
        reverse(p);
    if (oddX != oddZ) {
        Node *node = func_001044FC(p->current.x, p->current.z, p->previous.x, p->previous.z);
        if (node) {
            s32 dir = func_00105B30(node->exits, 4);
            p->back = p->front;
            p->next = D_006301E0[dir];
            s32 best = -1, distance = 100;
            target.q = func_00108830();
            f32 targetX = target[0];
            s32 tx = func_00105C74(func_001044D0(), 0, targetX);
            f32 targetZ = target[2];
            s32 tz = func_00105C74(func_001044D0(), 1, targetZ);
            /* Choose the open exit with the shortest grid distance to the target. */
            for (s32 i = 0; i < 4; i++) {
                s32 dx = x - (s32)p->front[0] - (s32)D_006301E0[i][0] - tx;
                s32 dz = z - (s32)p->front[2] - (s32)D_006301E0[i][2] - tz;
                s32 d = (s32)absolute(dx) + (s32)absolute(dz);
                if (node->exits[i] && d < distance) {
                    distance = d;
                    best = i;
                }
            }
            if (best != -1)
                p->next = D_006301E0[best];
        }
        reverse(p);
    }
}
