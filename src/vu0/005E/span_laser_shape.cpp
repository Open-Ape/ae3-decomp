/* matching device: -mvu0-use-vf1-vf31 enables the vector math. */
#include "game/entity/InfraredRaysEntity.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0.w supplies one for the reciprocal square root. */
register Vec unit asm("vf0");

struct Matrix { s128 r[4]; };
struct Pose { Vec pos, rotation; s128 scale, data[4]; };

extern "C" {
void InfraredRaysEntity_start(InfraredRaysEntity *);
void EntityTransform_construct(Pose *);
Vec InfraredRaysEntity_getEndPoint(InfraredRaysEntity *, s32);
s128 simd_withW(s128, f32);
void EntityModel_setPlace(void *, Pose *);
void EntityModels_preDraw(void **, void **, s32);
void TrackList_preDraw(void **, void **, s32);
void Matrix_construct(Matrix *);
Matrix *Matrix_fromQuaternion(Matrix *, s128);
void collision_addBox(s32, Vec, const Matrix *, s128, void *, s32);
}

static inline Vec sum(Vec v)
{
    v = __builtin_mips5900_vaddbc(11, v, v, 2, v);
    return __builtin_mips5900_vaddbc(15, v, v, 4, v);
}

/* matching device: read the low word of a quadword register as a float. */
static inline f32 low(Vec v)
{
    f32 f;
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}

static inline f32 dot(Vec a, Vec b)
{
    return low(sum(__builtin_mips5900_vmul(15, a, b, a)));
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
    return simd_withW((s128)axis, s * 0.5f);
}

static inline Matrix quatMatrix(s128 q)
{
    Matrix m;
    Matrix_construct(&m);
    return *Matrix_fromQuaternion(&m, q);
}

extern "C" void InfraredRaysEntity_preDraw(InfraredRaysEntity *self)
{
    if (!self->started)
        InfraredRaysEntity_start(self);
    self->trigger.on = self->trigger.next;
    Pose pose;
    EntityTransform_construct(&pose);
    {
        Vec a = InfraredRaysEntity_getEndPoint(self, 0);
        Vec b = InfraredRaysEntity_getEndPoint(self, 1);
        a = __builtin_mips5900_vadd(15, a, b, a);
        pose.pos = __builtin_mips5900_vmulf(15, a, 0.5f, a);
    }
    Vec end = InfraredRaysEntity_getEndPoint(self, 1);
    Vec start = InfraredRaysEntity_getEndPoint(self, 0);
    Vec delta = __builtin_mips5900_vsub(15, end, start, end);
    f32 length = __builtin_sqrtf(dot(delta, delta));
    Vec direction = normalize(delta);
    s128 rotation = between((Vec)m2c_ee_vec4_bits(1.0f, 0.0f, 0.0f, 0.0f), direction);
    void *model = self->model;
    pose.rotation = (Vec)rotation;
    pose.scale = m2c_ee_vec4_bits(length * 0.016666666f, 1.0f, 1.0f, 0.0f);
    EntityModel_setPlace(model, &pose);
    {
        void **last = self->modelsEnd;
        void **first = self->models;
        EntityModels_preDraw(first, last, 0);
    }
    {
        void **last = self->partsEnd;
        void **first = self->parts;
        TrackList_preDraw(first, last, 0);
    }
    s128 xy = m2c_ee_ppacw_bits(0.25f, length);
    s128 zw = m2c_ee_ppacw_bits(0.0f, 0.25f);
    s128 size = m2c_ee_ppacw(zw, xy);
    Matrix m = quatMatrix(rotation);
    collision_addBox(1, pose.pos, &m, size, self, 0);
}
