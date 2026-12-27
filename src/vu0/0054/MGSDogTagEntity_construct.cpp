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
void LineHit_constructAnyRadius(RayHit *, Vec, Vec, s32, f32, s32, s32);
void *getSceneManager();
void *SceneManager_find(void *, const Name *);
void Octaword_fromText(Name *, const char *);
void Matrix_construct(Matrix *);
f32 fastSin(f32);
f32 fastCos(f32);
s128 simd_Vector_make(f32, f32, f32, f32);
s128 simd_withW(Vec, f32);
void *Scene_createModel(void *, const Name *, const Matrix *, s32);
f32 Vector_dot(Vec, Vec);
s32 sound_playAt(const Name *, s128, s32, s32, s32, s32, s32, f32);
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
    s128 x = simd_Vector_make(c, 0.0f, -s, 0.0f), y = simd_Vector_make(0.0f, 1.0f, 0.0f, 0.0f),
         z = simd_Vector_make(s, 0.0f, c, 0.0f), w = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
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
    height += __builtin_sqrtf(Vector_dot(d, d)) * 0.7f;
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
    self->rotation = m2c_ee_vec4_bits(0.0f, 3.1415927f, 0.0f, 0.0f);
    self->model = 0;
    self->place = start;
    self->ground = target;
    self->offset = 0;

    RayHit hit;
    Vec bottom = sub((Vec)target, scale(unitY(), 100.0f));
    Vec top = add((Vec)target, scale(unitY(), 20.0f));
    LineHit_constructAnyRadius(&hit, top, bottom, 0, 0.0f, 0, 0);
    if (hit.hit) {
        self->ground = setY(target, getY((Vec)hit.point));
        void *models = getSceneManager();
        Name name = D_006FA0B0;
        void *model = (void *)SceneManager_find(models, &name);
        Octaword_fromText(&name, D_006FA0E0);
        Matrix m;
        Matrix_construct(&m);
        setRotationY(m, getY(self->rotation));
        m.pos = simd_withW(add(add(self->place, self->offset), scale(unitY(), 4.0f)), 1.0f);
        self->model = Scene_createModel(model, &name, &m, 0);
        self->velocity = launch((Vec)start, (Vec)target);
        self->flags = 0;
        Octaword_fromText(&name, D_006FA0F0);
        sound_playAt(&name, start, 64, 64, 0, 0, 0, 1.0f);
    }
}
