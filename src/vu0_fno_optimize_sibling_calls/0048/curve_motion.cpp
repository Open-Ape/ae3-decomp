#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 enables the VU normalization.
   -fno-optimize-sibling-calls keeps the state change on the common exit. */
typedef float Vec __attribute__((vector_size(16)));

struct Curve {
    Vec basis[8];
    s128 point, tangent;
    void *coeff;
    f32 t;
    s32 flags, closed;
};

/* Layout inferred from state changes, curve samples and vertical motion.
   The two families differ by one word before their motion parameters. */
struct Motion {
    f32 start, initialSpeed, end;
    f32 arcStart, arcEnd;
};

struct Part {
    u8 pad[0x30];
    u8 active;
};

extern "C" s128 func_0044BD80(s128, s32, f32);

struct Point {
    s128 q;
    struct Lane {
        Point *const p;
        const s32 index;
        Lane(Point *p, s32 i) : p(p), index(i) {}
        s128 operator=(f32 value) const { return p->q = func_0044BD80(p->q, index, value); }
    };
    Lane operator[](s32 i) { return Lane(this, i); }
};

struct Object {
    u8 pad00[0x60];
    s32 step;
    u8 pad64[8];
    f32 timer;
    u8 pad70[8];
    u8 disabled;
    u8 pad79[0x77];
    s128 position, direction;
    u8 pad110[0x10];
    f32 dt;
    u8 pad124[0xC];
    s128 velocity, acceleration;
    u8 pad150[8];
    Part *left, *right;
    f32 size, angle, weight;
    u8 pad16C[4];
    Curve curve;
    Point target;
    f32 elapsed, speed, rate;
    u8 pad23C[4];
    union {
        Motion motion;
        struct { void *owner; Motion motion; } attached;
    };
    u8 pad258[0x1C8];
    u8 partA[0x20], partB[0x20];

    s32 activeStep() const
    {
        s32 state = -1;
        if (!disabled && !(timer > 0.0f))
            state = step;
        return state;
    }
};

extern "C" {
void func_00104470(Object *, s32);
void func_001043E8(Object *, s32, u8);
s128 func_0036F83C(Curve *);
s128 func_0036F8C8(Curve *);
s32 func_0036F954(Curve *, f32);
}

/* matching device: expand the Y vector at each use so zero pairs can be shared. */
static inline __attribute__((always_inline)) s128 vertical(f32 y)
{
    s128 zw = m2c_ee_ppacw_bits(0.0f, 0.0f);
    s128 xy = m2c_ee_ppacw_bits(y, 0.0f);
    return m2c_ee_ppacw(zw, xy);
}

static inline Vec normalized(Vec v)
{
    /* matching device: vf0.w supplies one for the reciprocal square root. */
    register Vec unit asm("vf0");
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    return __builtin_mips5900_vmulf(15, v, inv, v);
}

/* matching device: inline both cache tests and the endpoint comparison. */
static inline __attribute__((always_inline)) u8 advance(Object *p, f32 scale)
{
    Curve *c = &p->curve;
    func_0036F954(c, p->speed * scale);
    s128 *position = &p->position;
    s32 cached = p->curve.flags & 1;
    /* matching device: keep the byte conversion of the cache bit. */
    asm("" : "+r"(cached));
    s128 pos = ((u8)cached ? p->curve.point : func_0036F83C(c));
    s32 tangentFlag = p->curve.flags & 2;
    *position = pos;
    s128 *direction = &p->direction;
    s128 tangent = (tangentFlag ? p->curve.tangent : func_0036F8C8(c));
    Vec dir = normalized((Vec)tangent);
    *direction = (s128)dir;
    p->speed += p->rate * p->dt;
    return p->curve.t >= 1.0f;
}

struct Name { s128 lo, hi; };

extern "C" {
void func_0036F6DC(Curve *, s128, Vec, Vec, Vec, s32);
void func_0010CD14(void *);
void Entity_kill(Object *);
void Octaword_fromText(Name *, const char *);
void ExploadeEntity_create(Name *, const char *, s128, s128, void *);
extern const char D_006C1048[], D_006C1058[];
}

static inline Vec add(Vec a, Vec b)
{
    return __builtin_mips5900_vadd(15, a, b, a);
}

static inline Vec scale(Vec v, f32 f)
{
    return __builtin_mips5900_vmulf(15, v, f, v);
}

static inline void startArc(Object *p, f32 size, f32 delta)
{
    p->velocity = vertical(0.0f);
    p->acceleration = vertical(delta);
    p->direction = vertical(-1.0f);
    p->left->active = 1;
    p->right->active = 1;
    p->size = size;
    p->angle = 0.0f;
    p->weight = 1.0f;
    Vec rise = (Vec)vertical(600.0f);
    s128 origin = p->position;
    Vec target = (Vec)p->target.q;
    Vec control = add(scale(add((Vec)origin, target), 0.5f), rise);
    Vec launch = add((Vec)origin, scale((Vec)p->direction, 20.0f));
    func_0036F6DC(&p->curve, origin, launch, control, target, 0);
}

extern "C" {
s128 func_00108830();
f32 func_004748AC(Vec, Vec);
s128 func_00359D08();
}

/* matching device: specialize the motion offsets and scale in each state handler. */
template<bool attached> static inline __attribute__((always_inline)) void follow(Object *p, f32 scale)
{
    switch (p->activeStep()) {
    case 0: {
        func_00104470(p, 1);
        f32 initial = attached ? p->attached.motion.initialSpeed : p->motion.initialSpeed;
        f32 start = attached ? p->attached.motion.start : p->motion.start;
        f32 end = attached ? p->attached.motion.end : p->motion.end;
        p->velocity = vertical(initial);
        p->acceleration = vertical(end - start);
        p->direction = vertical(1.0f);
        p->speed = initial;
        p->rate = end;
        p->elapsed = 0.0f;
        break;
    }
    case 1:
        if (advance(p, scale))
            func_001043E8(p, 3, 1);
        break;
    case 2:
        break;
    }
}

extern "C" void func_0048164C(Object *p)
{
    follow<true>(p, 0.1f);
}

extern "C" void func_00486368(Object *p)
{
    follow<false>(p, 0.01f);
}

extern "C" void func_0048180C(Object *p)
{
    switch (p->activeStep()) {
    case 0:
        p->target[1] = 0.0f;
        func_00104470(p, 1);
        startArc(p, 4.0f, p->attached.motion.arcEnd - p->attached.motion.arcStart);
        break;
    case 1:
        p->size -= p->dt;
        p->angle += 2.0f * p->dt;
        if (p->size <= 2.0f)
            p->size = 2.0f;
        if (advance(p, 0.1f)) {
            func_0010CD14(p->partB);
            /* matching device: pack the unit Y direction in t6 and t7 across name setup. */
            register s32 one asm("t6") = 0x3F800000;
            register s32 zero asm("t7") = 0;
            s128 xy = m2c_ee_ppacw_bits(one, zero);
            s128 zw = m2c_ee_ppacw_bits(zero, zero);
            s128 up = m2c_ee_ppacw(zw, xy);
            /* matching device: the name occupies the second pair of quadwords. */
            Name name[2];
            Octaword_fromText(&name[1], D_006C1048);
            ExploadeEntity_create(&name[1], D_006C1058, p->position, up, p->attached.owner);
            Entity_kill(p);
        }
        break;
    case 2:
        break;
    }
}

extern "C" void func_00486528(Object *p)
{
    switch (p->activeStep()) {
    case 0: {
        Point goal, origin;
        goal.q = func_00108830();
        Point *dest = &p->target;
        goal[1] = 0.0f;
        origin.q = p->position;
        s128 flat = (origin[1] = 0.0f);
        Vec a = (Vec)goal.q, b = (Vec)flat;
        Vec middle = scale(add(a, b), 0.5f);
        Vec delta = __builtin_mips5900_vsub(15, a, b, a);
        f32 distance = __builtin_sqrtf(func_004748AC(delta, delta)) * 0.5f;
        f32 bound;
        /* matching device: keep the maximum separate from its two operands. */
        asm("max.s %0,%1,%2" : "=&f"(bound) : "f"(distance), "f"(150.0f));
        /* matching device: carry the radius across the direction lookup in s1. */
        register f32 radius asm("s1") = bound;
        Vec random = (Vec)func_00359D08();
        /* matching device: reload the midpoint into vf3 before scaling the offset. */
        register Vec center asm("vf3") = middle;
        Vec factor = __builtin_mips5900_vpromotef(radius);
        Vec offset = __builtin_mips5900_vmulbc(15, random, factor, 1, random);
        Vec target = __builtin_mips5900_vadd(15, offset, center, offset);
        dest->q = (s128)target;
        (*dest)[1] = 0.0f;
        func_00104470(p, 1);
        startArc(p, 8.0f, p->motion.arcEnd - p->motion.arcStart);
        break;
    }
    case 1: {
        f32 limit = 4.0f;
        p->angle += p->dt * 2.0f;
        f32 size = p->size - p->dt * limit;
        limit = limit >? size;
        p->size = limit;
        if (advance(p, 0.01f)) {
            func_0010CD14(p->partA);
            func_001043E8(p, 4, 1);
        }
        break;
    }
    case 2:
        break;
    }
}
