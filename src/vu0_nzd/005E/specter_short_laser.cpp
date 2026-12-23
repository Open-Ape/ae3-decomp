/* matching device: -mno-check-zero-division for the frame remainder and -mvu0-use-vf1-vf31 for the vector math. */
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0.w supplies one for the reciprocal square root. */
register Vec unit asm("vf0");

struct Name { m2c_ee_v4si lo, hi; };
struct Entry { Vec point; u128 data[6]; };
struct Matrix { s128 r[4]; };
struct Actor {
    u8 pad[0x16C];
    void *model;
};
/* The state that func_005E1DE8 also handles. */
struct State {
    u8 pad[0x14];
    Actor *actor;
    u8 pad18[0x38];
    f32 clock;
    u8 pad54[4];
    s32 frame, count;
};

extern "C" {
extern const char D_00718B08[], D_00718D38[], D_00718D48[], D_00718D60[], D_00718D70[], D_00718D78[], D_00718D88[],
    D_00718D98[];
void func_0037C0D8(const char *);
f32 func_0037B960(const char *, f32);
Entry *func_005E25D0(Entry *, void *);
void func_00379864(Entry *);
Vec func_0037A948();
s128 func_0044C3C8(s128, f32);
void func_00441F40(Matrix *);
Matrix *func_00359E74(Matrix *, s128);
f32 Timer_get(f32 *);
f32 fastCos(f32);
f32 fastSin(f32);
void Octaword_fromText(Name *, const char *);
s32 func_0037EF48(void *, const Name *, Matrix *);
void BulletEntity_006AEAB8_create(Name *, const char *, s128, s128, void *);
}

static inline Vec sum(Vec v)
{
    v = __builtin_mips5900_vaddbc(11, v, v, 2, v);
    return __builtin_mips5900_vaddbc(15, v, v, 4, v);
}

static inline Vec normalize(Vec v)
{
    Vec r;
    r = __builtin_mips5900_vmul(15, v, v, r);
    r = __builtin_mips5900_vaddbc(11, r, r, 2, r);
    r = __builtin_mips5900_vaddbc(15, r, r, 4, r);
    r = __builtin_mips5900_vmulf(15, v, __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, r, 1)), r);
    return r;
}

static inline f32 dot(Vec a, Vec b)
{
    f32 f;
    Vec d = sum(__builtin_mips5900_vmul(15, a, b, a));
    /* matching device: read the low word of a quadword register as a float. */
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(d));
    return f;
}

static inline Vec cross(Vec a, Vec b)
{
    return __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(a, b), b, a);
}

/* Shortest rotation from one unit vector to another. */
static inline s128 between(Vec a, Vec to)
{
    /* matching device: keep the first vector in vf2 for the dot and cross products. */
    register Vec from asm("vf2") = a;
    __asm__("" : "+j"(from));
    f32 s = dot(from, to) + 1.0f;
    s = __builtin_sqrtf(s + s);
    Vec axis = cross(from, to);
    axis = __builtin_mips5900_vmulf(15, axis, 1.0f / s, axis);
    return func_0044C3C8((s128)axis, s * 0.5f);
}

static inline Vec transform(const Matrix &m, Vec p)
{
    Vec t = p;
    t = __builtin_mips5900_vmulbc(15, (Vec)m.r[0], p, 1, t);
    t = __builtin_mips5900_vmaddbc(15, t, (Vec)m.r[1], p, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, (Vec)m.r[2], p, 4, t);
    return __builtin_mips5900_vmaddbc(15, t, (Vec)m.r[3], p, 8, t);
}

extern "C" void func_005E1B04(State *self)
{
    func_0037C0D8(D_00718B08);
    func_0037B960(D_00718D38, 0.0f);
    if (self->frame % (s32)func_0037B960(D_00718D38, 0.0f) != 0)
        return;
    Name key;
    key.hi = key.lo = (m2c_ee_v4si)(s128)0;
    union { Entry entry; Matrix matrix; } space;
    func_005E25D0(&space.entry, self->actor);
    s128 start = (s128)space.entry.point;
    func_0037C0D8(D_00718B08);
    func_00379864(&space.entry);
    Vec target = func_0037A948();
    space.entry.point = target;
    f32 height = func_0037B960(D_00718D48, 0.0f);
    Vec point = __builtin_mips5900_vadd(15, target, (Vec)m2c_ee_vec4_bits(0.0f, height, 0.0f, 0.0f), point);
    space.entry.point = point;
    Vec delta = __builtin_mips5900_vsub(15, point, (Vec)start, delta);
    s128 rotation = between((Vec)m2c_ee_vec4_bits(0.0f, 0.0f, 1.0f, 1.0f), normalize(delta));
    func_00441F40(&space.matrix);
    Matrix aim = *func_00359E74(&space.matrix, rotation);
    func_0037B960(D_00718D60, 0.0f);
    func_0037B960(D_00718D70, 0.0f);
    Timer_get(&self->clock);
    f32 angle = Timer_get(&self->clock) * func_0037B960(D_00718D78, 0.0f);
    fastCos(angle);
    fastSin(angle);
    func_00441F40(&space.matrix);
    void *model = self->actor->model;
    Name snap;
    Octaword_fromText(&snap, D_00718D88);
    func_0037EF48(model, &snap, &space.matrix);
    self->count++;
    Vec direction = transform(space.matrix, (Vec)m2c_ee_vec4_bits(0.0f, 0.0f, 1.0f, 0.0f));
    BulletEntity_006AEAB8_create(&key, D_00718D98, start, (s128)direction, self->actor);
}
