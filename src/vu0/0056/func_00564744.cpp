#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 enables the VU operations and constant vector. */
typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 supplies the homogeneous origin. */
register Vec unit asm("vf0");

/* Field names inferred from the curve, timer, joint and model updates. */
struct Matrix { s128 row[4]; };
struct Curve {
    Matrix basis[2];
    s128 point, tangent;
    void *coeff;
    f32 t;
    s32 flags, closed;
};
struct State { s32 low, high; };
union Name { Vec v[2]; s128 bits[2]; };
struct Model {
    u8 pad00[0x40];
    s128 position;
    u8 pad50[0xCD];
    u8 flag;
};
struct Owner {
    void *vt;
    s32 id;
    u8 pad08[0xC];
    Model *model;
    u8 pad18[8];
    void *target;
};
struct Action {
    void *vt;
    Owner *owner;
    State state;
    u8 pad10[0x30];
    char effect[32];
    f32 speed;
    s128 points[16];
    s32 count, index;
    u8 timer[0x38];
    Curve curve;
    f32 roll, duration, elapsed;
};
extern "C" {
extern f32 D_00635488;
extern const State D_007066E8;
extern const Name D_00706700, D_00706720;
void func_00441F40(Matrix *);
void func_0036F5F4(Curve *, Vec, s128, Vec, s32);
s32 func_00313C08(void *);
s32 func_0036F954(Curve *, f32);
u8 func_00275ED4(Model *, s32);
void *func_003167C8(void *);
void func_00277E6C(Matrix *, Model *, const Name *);
s128 func_00468E24(const Matrix *, Vec);
void func_00238F88(Name *, const char *, s128, s128, void *, s32);
Vec func_0036F83C(Curve *);
s128 func_0036F8C8(Curve *);
f32 func_004748AC(Vec, Vec);
s32 func_00316174(Action *, s32);
f32 func_00359E48(s128);
f32 func_00276580(Model *);
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
s128 func_0044BD3C(f32, f32, f32, f32);
void func_0030FDCC(Owner *, const Name *, Matrix *);
void func_00276234(Model *, s128 *);
void func_00276538(Model *, s128);
void func_005653D8(Action *);
}

static inline Vec midpoint(Vec a, Vec b)
{
    Vec sum = __builtin_mips5900_vadd(15, a, b, a);
    return __builtin_mips5900_vmulf(15, sum, 0.5f, sum);
}

static inline u8 cached(s32 flags)
{
    s32 bit = flags & 1;
    /* matching device: preserve the byte test on the cache flag. */
    asm("" : "+r"(bit));
    return bit;
}

static inline f32 whole(f32 x)
{
    /* matching device: keep both conversions in the FPU. */
    asm("cvt.w.s %0,%1\n\tcvt.s.w %0,%0" : "=f"(x) : "f"(x));
    return x;
}

extern "C" s32 func_00564744(Action *p, s32 flags)
{
    /* The temporary curve and the pair of rotation matrices share storage. */
    union {
        Curve segment;
        Matrix matrices[2];
    } work;
    Name joint, name;
    State copy, next;
    s128 position;
    f32 step = D_00635488;
    Model *model = p->owner->model;
    if (p->elapsed <= 0.0f) {
        Curve *dest = &p->curve;
        s32 i = p->index;
        s128 a = p->points[i], b = p->points[i + 1], c = p->points[i + 2];
        Vec start = midpoint((Vec)a, (Vec)b);
        Vec end = midpoint((Vec)b, (Vec)c);
        func_00441F40(&work.segment.basis[0]);
        func_00441F40(&work.segment.basis[1]);
        func_0036F5F4(&work.segment, start, b, end, 0);
        *dest = work.segment;
    } else if (func_00313C08(p->timer)) {
        model->flag = 1;
    }

    Curve *curve = &p->curve;
    f32 distance = p->elapsed <= 0.0f ? p->speed * (p->elapsed + step) : p->speed * step;
    if (func_0036F954(curve, distance)) {
        /* matching device: hold the owner and model in s0 and s1 across the effect calls. */
        register Owner *owner asm("s0") = p->owner;
        register Model *body asm("s1") = owner->model;
        void *target = owner->target;
        if (func_00275ED4(body, 0) && func_003167C8(target)) {
            Name *key = &name;
            s32 id = owner->id;
            char *effect = p->effect;
            /* The two masks set xzw to zero and y to one. */
            Vec up;
            up = __builtin_mips5900_vsub(13, unit, unit, up);
            up = __builtin_mips5900_vaddbc(2, unit, unit, 8, up);
            s128 axis = (s128)up;
            joint = D_00706700;
            func_00277E6C(&work.matrices[0], body, &joint);
            s128 point = func_00468E24(&work.matrices[0], unit);
            name.bits[1] = name.bits[0] = 0;
            func_00238F88(key, effect, point, axis, func_003167C8(target), id);
        }
        f32 *elapsed = &p->elapsed;
        bool ready = bool(p->curve.flags & 1);
        s128 from = model->position;
        Vec point = ready ? (Vec)p->curve.point : func_0036F83C(curve);
        Vec delta = __builtin_mips5900_vsub(15, (Vec)from, point, point);
        *elapsed = -__builtin_sqrtf(func_004748AC(delta, delta)) / p->speed;
        p->elapsed = p->elapsed >? (step * -0.99f);
        if (++p->index == p->count - 2) {
            next = D_007066E8;
            copy.low = p->state.low = next.low;
            copy.high = p->state.high = next.high;
        }
        return func_00316174(p, flags);
    }
    p->elapsed += step;
    s128 tangent = (p->curve.flags & 2) ? p->curve.tangent : func_0036F8C8(curve);
    Owner *owner = p->owner;
    Model *body = owner->model;
    f32 heading = func_00359E48(tangent);
    f32 current = func_00276580(body);
    /* matching device: subtract into f1 without overwriting either input. */
    register f32 diff asm("$f1");
    asm("sub.s %0,%1,%2" : "=&f"(diff) : "f"(heading), "f"(current));
    f32 angle;
    const f32 pi = 3.1415927f, turn = 6.2831855f;
    if (diff < 0) {
        diff -= pi;
        diff -= whole(diff / turn) * turn;
        angle = diff + pi;
    } else {
        diff += pi;
        diff -= whole(diff / turn) * turn;
        angle = diff - pi;
    }

    /* matching device: keep the bank in f20 and the limit and gain addresses in t4 and t5. */
    register f32 bank asm("$f20") = angle * -30.0f;
    f32 previous = p->roll * 0.92499995f;
    static const f32 upper = 0.7853982f, gainValue = 0.075f;
    register const f32 *hi asm("t4") = &upper;
    register const f32 *weight asm("t5") = &gainValue;
    f32 gain;
    /* matching device: clamp in place, reusing the upper limit register for the gain. */
    asm("max.s %0,%0,%1" : "+f"(bank) : "f"(-0.7853982f));
    asm("lwc1 %1,0(%2)\n\tmin.s %0,%0,%1\n\tlwc1 %1,0(%3)"
        : "+f"(bank), "=&f"(gain) : "r"(hi), "r"(weight));
    f32 roll = previous + bank * gain;
    p->roll = roll;

    Matrix &m = work.matrices[1];
    func_00441F40(&m);
    f32 sine = func_0036DA14(roll);
    f32 cosine = func_0036DBF4(roll);
    s128 x = func_0044BD3C(cosine, sine, 0, 0);
    s128 y = func_0044BD3C(-sine, cosine, 0, 0);
    s128 z = func_0044BD3C(0, 0, 1, 0);
    s128 w = func_0044BD3C(0, 0, 0, 1);
    m.row[0] = x;
    m.row[1] = y;
    m.row[2] = z;
    m.row[3] = w;
    work.matrices[0] = m;
    name = D_00706720;
    func_0030FDCC(owner, &name, &work.matrices[0]);
    if (cached(p->curve.flags))
        position = p->curve.point;
    else {
        Vec v = func_0036F83C(curve);
        position = (s128)v;
    }
    func_00276234(model, &position);
    func_00276538(model, (p->curve.flags & 2) ? p->curve.tangent : func_0036F8C8(curve));
    func_005653D8(p);
    return 0;
}
