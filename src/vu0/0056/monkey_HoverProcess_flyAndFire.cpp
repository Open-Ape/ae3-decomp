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
/* matching device: the returned matrix is built in its place; an assignment would copy it there. */
inline void *operator new(__SIZE_TYPE__, void *p) throw() { return p; }
extern "C" {
extern f32 game_pictureTime;
extern const State monkey_HoverProcess_Step_SlowDown;
extern const Name D_00706700, D_00706720;
void Matrix_construct(Matrix *);
void Curve_setThreePoints(Curve *, Vec, s128, Vec, s32);
s32 MonkeyMotion_isAtAnyTrigger(void *);
s32 Curve_move(Curve *, f32);
u8 Puppet_isOnScreen(Model *, s32);
void *senses_getEnemy(void *);
Matrix Puppet_markMatrixByName(Model *, const Name *);
s128 multiplyMatrixVector(const Matrix *, Vec);
void Missile_create(Name *, const char *, s128, s128, void *, s32);
Vec Curve_calculatePoint(Curve *);
s128 Curve_calculateTangent(Curve *);
f32 Vector_dot(Vec, Vec);
s32 monkeyProcess_update(Action *, s32);
f32 angleOfDirection(s128);
f32 Puppet_getAngle(Model *);
f32 fastSin(f32);
f32 fastCos(f32);
s128 simd_Vector_make(f32, f32, f32, f32);
void monkeyBody_turnJoint(Owner *, const Name *, Matrix *);
void Puppet_setPosition(Model *, s128 *);
void Puppet_setDirection(Model *, s128);
void monkey_HoverProcess_moveEffects(Action *);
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

/* matching device: keep the two EE clamp instructions in the same register. */
static inline f32 clamp(f32 value, f32 low, f32 high)
{
    asm("max.s %0,%0,%1" : "+f"(value) : "f"(low));
    asm("min.s %0,%0,%1" : "+f"(value) : "f"(high));
    return value;
}

/* Main step of the attack in flight: the monkey flies in curves, leans into them and, if it is on the screen, fires a
 * missile at its enemy after each. */
extern "C" s32 monkey_HoverProcess_flyAndFire(Action *p, s32 flags)
{
    /* The temporary curve and the pair of rotation matrices share storage. */
    union {
        Curve segment;
        Matrix matrices[2];
    } work;
    Name joint, name;
    State copy, next;
    s128 position;
    f32 step = game_pictureTime;
    Model *model = p->owner->model;
    if (p->elapsed <= 0.0f) {
        Curve *dest = &p->curve;
        s32 i = p->index;
        s128 a = p->points[i], b = p->points[i + 1], c = p->points[i + 2];
        Vec start = midpoint((Vec)a, (Vec)b);
        Vec end = midpoint((Vec)b, (Vec)c);
        Matrix_construct(&work.segment.basis[0]);
        Matrix_construct(&work.segment.basis[1]);
        Curve_setThreePoints(&work.segment, start, b, end, 0);
        *dest = work.segment;
    } else if (MonkeyMotion_isAtAnyTrigger(p->timer)) {
        model->flag = 1;
    }

    Curve *curve = &p->curve;
    f32 distance = p->elapsed <= 0.0f ? p->speed * (p->elapsed + step) : p->speed * step;
    if (Curve_move(curve, distance)) {
        /* matching device: hold the owner and model in s0 and s1 across the effect calls. */
        register Owner *owner asm("s0") = p->owner;
        register Model *body asm("s1") = owner->model;
        void *target = owner->target;
        if (Puppet_isOnScreen(body, 0) && senses_getEnemy(target)) {
            Name *key = &name;
            s32 id = owner->id;
            char *effect = p->effect;
            /* The two masks set xzw to zero and y to one. */
            Vec up;
            up = __builtin_mips5900_vsub(13, unit, unit, up);
            up = __builtin_mips5900_vaddbc(2, unit, unit, 8, up);
            s128 axis = (s128)up;
            joint = D_00706700;
            new (&work.matrices[0]) Matrix(Puppet_markMatrixByName(body, &joint));
            s128 point = multiplyMatrixVector(&work.matrices[0], unit);
            name.bits[1] = name.bits[0] = 0;
            Missile_create(key, effect, point, axis, senses_getEnemy(target), id);
        }
        f32 *elapsed = &p->elapsed;
        bool ready = bool(p->curve.flags & 1);
        s128 from = model->position;
        Vec point = ready ? (Vec)p->curve.point : Curve_calculatePoint(curve);
        Vec delta = __builtin_mips5900_vsub(15, (Vec)from, point, point);
        *elapsed = -__builtin_sqrtf(Vector_dot(delta, delta)) / p->speed;
        p->elapsed = p->elapsed >? (step * -0.99f);
        if (++p->index == p->count - 2) {
            next = monkey_HoverProcess_Step_SlowDown;
            copy.low = p->state.low = next.low;
            copy.high = p->state.high = next.high;
        }
        return monkeyProcess_update(p, flags);
    }
    p->elapsed += step;
    s128 tangent = (p->curve.flags & 2) ? p->curve.tangent : Curve_calculateTangent(curve);
    Owner *owner = p->owner;
    Model *body = owner->model;
    f32 heading = angleOfDirection(tangent);
    f32 current = Puppet_getAngle(body);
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

    f32 bank = clamp(angle * -30.0f, -0.7853982f, 0.7853982f);
    const f32 gain = 0.075f;
    f32 roll = p->roll * (1.0f - gain) + bank * gain;
    p->roll = roll;

    Matrix &m = work.matrices[1];
    Matrix_construct(&m);
    f32 sine = fastSin(roll);
    f32 cosine = fastCos(roll);
    s128 x = simd_Vector_make(cosine, sine, 0, 0);
    s128 y = simd_Vector_make(-sine, cosine, 0, 0);
    s128 z = simd_Vector_make(0, 0, 1, 0);
    s128 w = simd_Vector_make(0, 0, 0, 1);
    m.row[0] = x;
    m.row[1] = y;
    m.row[2] = z;
    m.row[3] = w;
    work.matrices[0] = m;
    name = D_00706720;
    monkeyBody_turnJoint(owner, &name, &work.matrices[0]);
    if (cached(p->curve.flags))
        position = p->curve.point;
    else {
        Vec v = Curve_calculatePoint(curve);
        position = (s128)v;
    }
    Puppet_setPosition(model, &position);
    Puppet_setDirection(model, (p->curve.flags & 2) ? p->curve.tangent : Curve_calculateTangent(curve));
    monkey_HoverProcess_moveEffects(p);
    return 0;
}
