#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 enables the vector arithmetic. */
typedef float Vec __attribute__((vector_size(16)));

struct Point;
struct Lane {
    Point *const p;
    const s32 index;
    Lane(Point *p, s32 i) : p(p), index(i) {}
    operator f32() const;
    s128 operator=(f32 f) const;
};
struct Point {
    s128 q;
    Point() {}
    Point(s128 v) : q(v) {}
    Lane operator[](s32 i) { return Lane(this, i); }
};

struct Matrix { s128 row[4]; };

/* Result of a collision query between two points. */
struct Hit {
    s128 point;
    s128 normal;
    u8 pad20[0xC];
    bool hit;
};

extern "C" {
extern u8 D_00698E48[];
s32 func_001082F4(void);
s128 func_00108548(void);
s128 func_00108830(void);
f32 func_0036F548(void *, f32, f32);
void func_00441F40(Matrix *);
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
s128 func_0044BD3C(f32, f32, f32, f32);
s128 func_0044BD80(s128, s32, f32);
void func_0029023C(Hit *, s128, s128, s32, s32, s32);
}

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

inline s128 Lane::operator=(f32 f) const
{
    return p->q = func_0044BD80(p->q, index, f);
}

/* matching device: pack the low pair before the high pair. */
static inline s128 packLowFirst(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}

static inline Vec add(Vec a, Vec b)
{
    return __builtin_mips5900_vadd(15, a, b, a);
}

static inline Vec sub(Vec a, Vec b)
{
    return __builtin_mips5900_vsub(15, a, b, a);
}

static inline Vec transform(const Matrix &m, Vec v)
{
    s128 r0 = m.row[0], r1 = m.row[1], r2 = m.row[2], r3 = m.row[3];
    Vec t, o;
    t = __builtin_mips5900_vmulbc(15, (Vec)r0, v, 1, t);
    t = __builtin_mips5900_vmaddbc(15, t, (Vec)r1, v, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, (Vec)r2, v, 4, t);
    o = __builtin_mips5900_vmaddbc(15, t, (Vec)r3, v, 8, o);
    return o;
}

static inline void rotation(Matrix &result, f32 angle)
{
    Matrix m;
    func_00441F40(&m);
    f32 s = func_0036DA14(angle);
    f32 c = func_0036DBF4(angle);
    s128 x = packLowFirst(c, 0.0f, -s, 0.0f);
    s128 y = func_0044BD3C(0.0f, 1.0f, 0.0f, 0.0f);
    s128 z = func_0044BD3C(s, 0.0f, c, 0.0f);
    s128 w = func_0044BD3C(0.0f, 0.0f, 0.0f, 1.0f);
    m.row[0] = x;
    m.row[1] = y;
    m.row[2] = z;
    m.row[3] = w;
    result = m;
}

/* Pick a reachable ground point at the given distance from the player, trying random directions. */
extern "C" s128 func_00468A8C(f32 distance)
{
    s128 origin;
    if (func_001082F4())
        origin = func_00108548();
    else
        origin = func_00108830();
    bool done = false;
    s32 tries = 0;
    Point spot;
    do {
        Matrix turn;
        f32 high = 3.1415927f, low = -3.1415927f;
        rotation(turn, func_0036F548(D_00698E48, low, high));
        s128 ahead = packLowFirst(0.0f, 0.0f, -distance, 0.0f);
        Vec offset = transform(turn, (Vec)ahead);
        Vec sum = add((Vec)origin, offset);
        s128 place = (s128)sum;
        s128 up = packLowFirst(0.0f, 100.0f, 0.0f, 0.0f);
        Hit ground;
        Vec below = sub((Vec)place, (Vec)up);
        s128 bottom = (s128)below;
        Vec above = add((Vec)place, (Vec)up);
        func_0029023C(&ground, (s128)above, bottom, 0, 0, 0);
        spot.q = place;
        if (!ground.hit && tries < 50) {
            tries++;
        } else {
            spot.q = ground.point;
            if (spot[1] < 0.0f)
                spot[1] = 0.0f;
            s128 lift = packLowFirst(0.0f, 20.0f, 0.0f, 0.0f);
            Vec from = add((Vec)origin, (Vec)lift);
            Vec to = add((Vec)spot.q, (Vec)lift);
            Hit wall;
            func_0029023C(&wall, (s128)from, (s128)to, 0, 0, 0);
            if (wall.hit) {
                if (tries < 75)
                    tries++;
                else
                    done = true;
            } else {
                done = true;
            }
        }
    } while (!done && tries < 100);
    return spot.q;
}
