/* matching device: -mvu0-use-vf1-vf31 enables the vector arithmetic. */
#include "game/entity/MGSDogTagEntity.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 supplies the constant W lane. */
register Vec unit asm("vf0");

typedef simd::Octaword Name;
struct Matrix { s128 x, y, z, pos; };
struct RayHit {
    s128 point, normal;
    u8 pad20[12];
    bool hit;
};

extern "C" {
extern const char D_006FA0D0[], D_006FA0E0[], D_006FA0F0[];
extern const Name D_006FA0B0;
extern const void *const MGSDogTagEntity_vtable[];
void Entity_construct_base(MGSDogTagEntity *, const char *, s32, s32, s32);
void func_0028FFB0(RayHit *, Vec, Vec, s32, f32, s32, s32);
void *func_00281870();
void *func_0028197C(void *, const Name *);
void Octaword_fromText(Name *, const char *);
void func_00441F40(Matrix *);
f32 fastSin(f32);
f32 fastCos(f32);
s128 func_0044BD3C(f32, f32, f32, f32);
s128 func_0044C3C8(Vec, f32);
void *func_0027F8CC(void *, const Name *, const Matrix *, s32);
f32 func_004748AC(Vec, Vec);
s32 func_0036252C(const Name *, s128, s32, s32, s32, s32, s32, f32);
}

static inline Vec add(Vec a, Vec b)
{
    return __builtin_mips5900_vadd(15, a, b, a);
}

static inline Vec sub(Vec a, Vec b)
{
    return __builtin_mips5900_vsub(15, a, b, a);
}

static inline Vec scale(Vec a, f32 f)
{
    return __builtin_mips5900_vmulf(15, a, f, a);
}

static inline Vec unitY()
{
    /* The two masked operations define all four lanes. */
    Vec v;
    v = __builtin_mips5900_vsub(13, unit, unit, v);
    return __builtin_mips5900_vaddbc(2, unit, unit, 8, v);
}

static inline f32 getY(Vec v)
{
    f32 y;
    /* matching device: read the rotated Y lane as a float. */
    asm("sll %0,%1,0" : "=r"(y) : "r"(m2c_ee_prot3w((s128)v)));
    return y;
}

static inline s128 setY(s128 v, f32 y)
{
    s128 lo;
    /* matching device: interleave the new Y with the original X. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), lo);
}

static inline void setRotationY(Matrix &m, f32 a)
{
    f32 s = fastSin(a);
    f32 c = fastCos(a);
    s128 x = func_0044BD3C(c, 0.0f, -s, 0.0f), y = func_0044BD3C(0.0f, 1.0f, 0.0f, 0.0f),
         z = func_0044BD3C(s, 0.0f, c, 0.0f), w = func_0044BD3C(0.0f, 0.0f, 0.0f, 1.0f);
    m.x = x;
    m.y = y;
    m.z = z;
    m.pos = w;
}

/* The later root of a*t*t + b*t + c. */
static inline f32 laterRoot(f32 a, f32 b, f32 c)
{
    f32 root = __builtin_sqrtf(b * b - 4.0f * a * c);
    f32 inv = 1.0f / (2.0f * a);
    f32 t0 = (-b - root) * inv;
    f32 t1 = (-b + root) * inv;
    return t1 >? t0;
}

static inline s128 launch(Vec from, Vec to)
{
    f32 height = getY(add(from, to)) * 0.5f - getY(from);
    Vec d = sub(from, to);
    height += __builtin_sqrtf(func_004748AC(d, d)) * 0.7f;
    f32 speed = __builtin_sqrtf(height * 0.2f);
    f32 time = laterRoot(-0.05f, speed, -getY(sub(to, from)));
    Vec velocity = scale(sub(to, from), 1.0f / time);
    return setY((s128)velocity, speed);
}

extern "C" void MGSDogTagEntity_construct(MGSDogTagEntity *self, s32 parent, s128 start, s128 target, s32 number)
{
    Entity_construct_base(self, D_006FA0D0, sizeof(MGSDogTagEntity), parent, 8);
    *(const void *const **)self = MGSDogTagEntity_vtable;
    self->number = number;
    self->rotation = (Vec)m2c_ee_vec4_bits(0.0f, 3.1415927f, 0.0f, 0.0f);
    self->model = 0;
    *(s128 *)&self->place = start;
    *(s128 *)&self->ground = target;
    *(s128 *)&self->offset = 0;

    RayHit hit;
    Vec bottom = sub((Vec)target, scale(unitY(), 100.0f));
    Vec top = add((Vec)target, scale(unitY(), 20.0f));
    func_0028FFB0(&hit, top, bottom, 0, 0.0f, 0, 0);
    if (hit.hit) {
        *(s128 *)&self->ground = setY(target, getY((Vec)hit.point));
        void *models = func_00281870();
        Name name = D_006FA0B0;
        void *model = (void *)func_0028197C(models, &name);
        Octaword_fromText(&name, D_006FA0E0);
        Matrix m;
        func_00441F40(&m);
        setRotationY(m, getY(self->rotation));
        m.pos = func_0044C3C8(add(add(self->place, self->offset), scale(unitY(), 4.0f)), 1.0f);
        self->model = func_0027F8CC(model, &name, &m, 0);
        self->velocity = (simd::Vector)launch((Vec)start, (Vec)target);
        self->flags = 0;
        Octaword_fromText(&name, D_006FA0F0);
        func_0036252C(&name, start, 64, 64, 0, 0, 0, 1.0f);
    }
}
