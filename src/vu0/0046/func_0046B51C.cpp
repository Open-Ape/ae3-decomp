#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 enables the vector operations and the unit in vf0. */
typedef float Vec __attribute__((vector_size(16)));
register Vec unit asm("vf0");

extern "C" s128 func_0044BD80(s128, s32, f32);

struct Point;
struct Lane {
    Point &p;
    s32 index;
    Lane(Point &p, s32 i) : p(p), index(i) {}
    operator f32() const;
    s128 operator=(f32 f) const;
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

inline s128 Lane::operator=(f32 f) const
{
    return p.q = func_0044BD80(p.q, index, f);
}

struct Matrix { s128 x, y, z, w; };
/* The last lane of the point holds the fraction of the segment that was blocked. */
struct Hit { Point point; Vec normal; u8 gap20[12]; bool hit; };

/* Field names follow the bounce: position, step time, velocity and gravity. */
struct Object {
    u8 pad[0x60];
    s32 state;
    u8 gap64[8];
    f32 timer;
    u8 gap70[8];
    u8 limit;
    u8 gap79[0x77];
    Point position;
    u8 gap100[0x20];
    f32 dt;
    u8 gap124[0xC];
    Point velocity;
    u8 gap140[0x4A0];
    f32 gravity;
    u8 gap5E4[0x1C];
    u8 dust[0xE0];
    u8 sound[0x80];
};

extern "C" {
extern u8 D_00698E48[];
void func_002903B8(Hit *, s128, s128, Object *, s32, s32, f32);
void func_0010CD14(void *);
void func_0010D080(void *, s128);
f32 func_0036F548(void *, f32, f32);
void func_00441F40(Matrix *);
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
s128 func_0044BD3C(f32, f32, f32, f32);
s128 func_00468E24(Matrix *, s128);
void func_0020C0F8(f32, f32, f32, f32);
f32 func_001044B8(Object *, s32);
void func_001043E8(Object *, s32, u8);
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

static inline Vec scale(Vec v, f32 f)
{
    return __builtin_mips5900_vmulf(15, v, f, v);
}

static inline Vec scaled(Point &v, f32 f)
{
    return scale((Vec)v.q, f);
}

static inline f32 dot(Vec a, Vec b)
{
    Vec d = __builtin_mips5900_vmul(15, a, b, a);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 f;
    /* matching device: extract the product sum from the low lane. */
    asm("sll %0,%1,0" : "=r"(f) : "r"((s128)d));
    return f;
}

static inline Vec normalized(Vec v)
{
    /* matching device: d is its own merge source, so the sum and the result share one register. A full mask replaces
       all four lanes, so the first value is never used. */
    Vec d;
    d = __builtin_mips5900_vmul(15, v, v, d);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, v, inv, d);
    return d;
}

static inline f32 fraction(Point point)
{
    return point[3];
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
    m.x = x;
    m.y = y;
    m.z = z;
    m.w = w;
    result = m;
}

extern "C" void func_0046B51C(Object *p)
{
    s32 state = -1;
    if (!p->limit && !(p->timer > 0.0f))
        state = p->state;
    if (state == -1)
        return;

    Vec old = (Vec)p->position.q;
    Vec moved = add(old, scaled(p->velocity, p->dt));
    p->position.q = (s128)moved;
    Vec lift = (Vec)m2c_ee_vec4_bits(0.0f, 5.0f, 0.0f, 0.0f);
    Hit hit;
    Vec from = add(old, lift);
    Vec to = add(moved, lift);
    func_002903B8(&hit, (s128)from, (s128)to, p, 0, 0, 5.0f);
    if (hit.hit) {
        Vec normal = hit.normal;
        Vec up = (Vec)m2c_ee_vec4_bits(0.0f, 1.0f, 0.0f, 0.0f);
        if (dot(normal, up) > 0.0f) {
            if (p->velocity[1] < 0.0f) {
                /* Read as a packed word: the sign test above has it in a register already. */
                s128 bits = p->velocity.q;
                Vec velocity = (Vec)bits;
                f32 speed = dot(up, velocity);
                Vec landed = add(old, scale(scale(velocity, 1.0f - fraction(hit.point)), p->dt));
                p->position.q = (s128)landed;
                func_0010CD14(p->sound);
                func_0010D080(p->dust, p->position.q);
                func_0010CD14(p->dust);
                Matrix turn;
                rotation(turn, func_0036F548(D_00698E48, -3.1415927f, 3.1415927f));
                Vec turned = (Vec)func_00468E24(&turn, p->velocity.q);
                Vec bounced = add(turned, scale(up, speed * -2.0f));
                p->velocity.q = (s128)bounced;
                func_0020C0F8(0.5f, 5.0f, 0.5f, 0.0f);
            }
        } else {
            Vec velocity = (Vec)p->velocity.q;
            f32 speed = dot(normal, velocity);
            Vec landed = add(old, scale(scale(velocity, 1.0f - fraction(hit.point)), p->dt));
            p->position.q = (s128)landed;
            Vec bounced = scale(add(velocity, scale(normal, speed * -2.0f)), 0.95f);
            p->velocity.q = (s128)bounced;
            f32 side = func_0036F548(D_00698E48, -2.0f, 2.0f);
            Vec push = scale(normalized((Vec)packLowFirst(side, 0.0f, 1.0f, 0.0f)), 20.0f);
            Vec pushed = add((Vec)p->velocity.q, push);
            p->velocity.q = (s128)pushed;
        }
    }
    p->velocity[1] = p->velocity[1] - p->gravity * p->dt;
    if (func_001044B8(p, 0) >= 5.0f)
        func_001043E8(p, 4, 1);
}
