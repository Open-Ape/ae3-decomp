#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 enables the vector operations and the unit in vf0. */
typedef float Vec __attribute__((vector_size(16)));
register Vec unit asm("vf0");

struct Point;
struct Lane {
    Point *const p;
    const s32 index;
    Lane(Point *p, s32 i) : p(p), index(i) {}
    operator f32() const;
};
struct Point {
    s128 q;
    Lane operator[](s32 i) { return Lane(this, i); }
};

inline Lane::operator f32() const
{
    s128 t;
    /* matching device: keep the shift latency before extracting a lane. */
    asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(index * 4), "r"(p->q));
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

/* Without the doubleword, as in the Japanese version, a cell has the alignment of a word. */
union Cell {
    struct { s32 x, z; } point;
#ifndef VERSION_SCPS_15096
    s64 value;
#endif
};

/* The later versions compare both numbers of a cell at once. */
#ifdef VERSION_SCPS_15096
#define DIFFERENT(a, b) ((a).point.x != (b).point.x || (a).point.z != (b).point.z)
#else
#define DIFFERENT(a, b) ((a).value != (b).value)
#endif

struct Node { u8 pad[0x10]; s32 exits[4]; };

/* Field names follow the two position samples and the grid direction choices. */
struct Grid {
#ifndef VERSION_SCPS_15096
    u8 pad00[0x10]; /* the Japanese class starts with its body, which comes after this in the others */
#endif
    u8 pad10[0x70];
    f32 timer;
    u8 pad84[0x110-0x84];
    Vec direction;
    u8 pad120[0x10];
    f32 dt;
    s128 position;
    Vec offset;
    u8 pad160[0x20];
    f32 angle;
#ifndef VERSION_SCPS_15096
    s128 last, older; /* the positions of the last two steps: not in the Japanese version */
#endif
    Cell previous, current;
    Point front, next, back;
    u8 pad1F0[0x1D58-0x1F0];
    f32 rate;
    u8 pad1D5C[0x2080-0x1D5C];
    f32 remaining;
    Curve curve;
    f32 speed, targetSpeed, scale;
    u8 track, seek;
    Cell target;
    u8 moving;
};

extern "C" {
extern Point D_006301E0[];
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
s32 func_0036F954(Curve *, f32);
s128 func_0036F83C(Curve *);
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

/* matching device: expand both curve constructions with the same temporary storage. */
static inline __attribute__((always_inline)) void rebuild(Grid *p)
{
    Curve *dest = &p->curve;
    s128 start = func_004493EC(p, 0);
    f32 x = sample(p->current.point.x);
    x = (x + sample(p->current.point.x + 1)) * 0.5f;
    f32 z = sample(p->current.point.z);
    z = (z + sample(p->current.point.z + 1)) * 0.5f;
    s128 center = func_0044BD3C(x, 0, z, 0);
    s128 end = func_004493EC(p, 1);
    *dest = Curve(start, center, end);
}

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

static inline Vec squared(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    return __builtin_mips5900_vaddbc(15, d, d, 4, d);
}

static inline f32 length(Vec v)
{
    f32 f;
    /* matching device: extract the squared length from the low lane. */
    Vec d = squared(v);
    asm("sll %0,%1,0" : "=r"(f) : "r"((s128)d));
    return __builtin_sqrtf(f);
}

static inline Vec normalized(Vec v)
{
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, squared(v), 1));
    return scale(v, inv);
}

static inline f32 absolute(f32 v)
{
    /* matching device: schedule each absolute value before the integer conversion. */
    asm("abs.s %0,%1" : "=f"(v) : "f"(v));
    return v;
}

extern "C" void func_0044809C(Grid *p)
{
    Point position, target;
    s32 paused = p->timer > 0.0f;
    /* matching device: keep the byte conversion on the timer test. */
    asm("" : "+r"(paused));
    if ((u8)paused)
        return;

    p->moving = 1;
    f32 speed = (p->targetSpeed - p->speed) * p->dt + p->speed;
    p->speed = speed;

    f32 sx = func_0036DA14(p->angle);
    f32 sz = func_0036DBF4(p->angle);
    s128 v1 = m2c_ee_vec4_bits(sx, 0, sz, 0);
    Vec tmp = scale((Vec)v1, 20.0f);
    s128 first = (s128)tmp;
    p->offset = (Vec)first;

    f32 cx = func_0036DBF4(p->angle * 1.3f);
    f32 cz = func_0036DA14(p->angle * 1.3f);
    /* matching device: pack the second offset in x then z order. */
    s128 xy = m2c_ee_ppacw_bits(0.0f, cx);
    s128 zw = m2c_ee_ppacw_bits(0.0f, cz);
    s128 v2 = m2c_ee_ppacw(zw, xy);
    Vec second = scale((Vec)v2, 10.0f);
    p->offset = add((Vec)first, second);
    p->angle += p->speed * p->dt * 0.01f;

    s32 done = func_0036F954(&p->curve, speed * p->dt);
    /* matching device: share v0 between the cached point and the evaluator result. */
    register s128 point asm("v0") = bool(p->curve.flags & 1) ? p->curve.point : func_0036F83C(&p->curve);
    s128 old = p->position;
    Vec from = (Vec)old;
#ifdef VERSION_SCPS_15096
    /* matching device: load the position before transferring the selected point. */
    asm("" : "+r"(point) : "j"(from));
#endif
    Vec to = (Vec)point;
    Vec diff = sub(to, from);
    /* matching device: recompute the difference for normalization after testing its length. */
    asm("" : "+j"(to));
    if (length(diff) > 0.1f) {
        p->direction = normalized(sub(to, from));
    }
#ifndef VERSION_SCPS_15096
    p->older = p->last;
    p->last = old;
#endif
    if (done) {
        Vec moved = add((Vec)old, scale(scale(p->direction, speed), p->dt));
        p->position = (s128)moved;
    } else {
        p->position = point;
    }

    p->remaining -= p->rate * p->dt;
    position.q = p->position;
    f32 px = position[0];
    s32 x = func_00105C74(func_001044D0(), 2, px);
    f32 pz = position[2];
    s32 z = func_00105C74(func_001044D0(), 3, pz);
    p->previous.point = p->current.point;
    p->current.point.x = x;
    p->current.point.z = z;
    if (DIFFERENT(p->previous, p->current)) {
        u8 oddX = bool(x & 1);
        u8 oddZ = bool(z & 1);
        if (!oddX && !oddZ) {
            p->back = p->front;
            p->front = p->next;
            rebuild(p);
        }
        if (oddX != oddZ) {
            Node *node = func_001044FC(p->current.point.x, p->current.point.z,
                                       p->previous.point.x, p->previous.point.z);
            if (node) {
                s32 dir = func_00105B30(node->exits, 4);
                p->back = p->front;
                p->next = D_006301E0[dir];
                s32 tx, tz;
                s32 best = -1, distance = 100;
                if (!p->track) {
                    if (!p->seek)
                        goto update;
                    tx = p->target.point.x;
                    tz = p->target.point.z;
                } else {
                    target.q = func_00108830();
                    f32 targetX = target[0];
                    tx = func_00105C74(func_001044D0(), 0, targetX);
                    f32 targetZ = target[2];
                    tz = func_00105C74(func_001044D0(), 1, targetZ);
                }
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
        update:
            rebuild(p);
        }
    }

#ifndef VERSION_SCPS_15096
    if (done) {
        func_0036F954(&p->curve, speed * p->dt);
        Vec end = (Vec)(bool(p->curve.flags & 1) ? p->curve.point : func_0036F83C(&p->curve));
        Vec mid = add(scale((Vec)p->last, 1.0f), scale(end, 1.0f));
        Vec dest = scale(mid, 0.5f);
        p->position = (s128)dest;
        p->curve.t = 0.0f;
        p->curve.flags = 0;
    }
#endif
}
