/* matching device: -mvu0-use-vf1-vf31 for the vector math and -fforce-addr for the shared matrix addresses. */
#include "game/entity/RollerHandleEntity.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 is the constant (0, 0, 0, 1). */
register Vec unit asm("vf0");

typedef simd::Octaword Name;
struct Row { s128 q; };
struct Matrix { Row row[4]; };

extern "C" {
extern const char D_0071BF50[]; /* radius_ */
extern const char D_0071BF98[]; /* roller.radius_sphere */
extern void *D_00699A00;
extern Vec D_00745200[];
void Matrix_construct(void *);
void Matrix_multiply(Matrix *, const Matrix *, const Matrix *);
/* matching device: quadwords where the matched definition of these callees takes float vectors; same registers. */
Matrix *Matrix_fromQuaternion(Matrix *, s128);
f32 simd_getX(s128);
f32 simd_getY(s128);
f32 simd_getZ(s128);
s128 simd_multiplyQuaternions(s128, s128);
s128 simd_Vector_make(f32, f32, f32, f32);
s128 simd_withW(s128, f32);
f32 fastSin(f32);
f32 fastCos(f32);
const Matrix *EntityTransform_makeMatrix(void *);
s32 Model_setMatrix(void *, const Matrix *);
Entity *entities_findByName(const Name *);
s128 quadword_fromText(const Name *);
void luaParam_setNamespaceFromEntity(RollerHandleEntity *);
f32 luaParam_getNumber(const char *, f32);
f32 TrapConfig_getNumber(void *, const char *);
void collision_addSphere(s32, s128, f32, RollerHandleEntity *, s32);
s32 Model_getShapes(void *);
s32 SensorSet_submit(s32, RollerHandleEntity *, s32, s32);
s32 Model_getCollision(void *);
s32 ModelCollision_submit(s32, RollerHandleEntity *);
void EntityStateMachine_preDraw(void *);
}

static inline Vec scale(Vec v, f32 s)
{
    Vec o;
    o = __builtin_mips5900_vmulf(15, v, s, o);
    return o;
}

static inline Vec withW(Vec v, f32 w)
{
    m2c_ee_v4si t;
    /* matching device: replace the last lane with a packed word interleave. */
    asm("ppacw %0,%1,%2" : "=r"(t) : "r"(w), "r"(v));
    t = __builtin_mips5900_prot3w(t);
    return (Vec)__builtin_mips5900_pcpyld((m2c_ee_v2di)t, (m2c_ee_v2di)v);
}

static inline Vec transform(const Matrix &m, Vec v)
{
    Vec x = (Vec)m.row[0].q, y = (Vec)m.row[1].q, z = (Vec)m.row[2].q, w = (Vec)m.row[3].q;
    Vec t, o;
    t = __builtin_mips5900_vmulbc(15, x, v, 1, t);
    t = __builtin_mips5900_vmaddbc(15, t, y, v, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, z, v, 4, t);
    o = __builtin_mips5900_vmaddbc(15, t, w, v, 8, o);
    return o;
}

static inline s128 turn(s128 axis, f32 half)
{
    f32 s = fastSin(half);
    Vec v;
    v = __builtin_mips5900_vmulf(15, (Vec)axis, s, v);
    return simd_withW((s128)v, fastCos(half));
}

static inline s128 fromEuler(s128 angles)
{
    s128 x = turn(simd_Vector_make(1.0f, 0.0f, 0.0f, 0.0f), simd_getX(angles) * 0.5f);
    s128 y = turn(simd_Vector_make(0.0f, 1.0f, 0.0f, 0.0f), simd_getY(angles) * 0.5f);
    s128 z = turn(simd_Vector_make(0.0f, 0.0f, 1.0f, 0.0f), simd_getZ(angles) * 0.5f);
    return simd_multiplyQuaternions(simd_multiplyQuaternions(z, y), x);
}

static inline Matrix rotate(s128 q)
{
    Matrix m;
    Matrix_construct(&m);
    return *Matrix_fromQuaternion(&m, q);
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix r;
    Matrix_construct(&r);
    Matrix_multiply(&r, &a, &b);
    return r;
}

/* matching device: a quadword last row keeps its store after the three vector rows. */
struct Diagonal {
    Vec x, y, z;
    s128 w;
};

/* A scale matrix: the diagonal of the size and w = 1. */
static inline void scaling(Diagonal &r, Diagonal &m, f32 s)
{
    Matrix_construct(&m);
    Vec size = (Vec)simd_Vector_make(s, s, s, s);
    m.x = __builtin_mips5900_vsub(14, size, size, size);
    m.y = __builtin_mips5900_vsub(13, size, size, size);
    m.z = __builtin_mips5900_vsub(11, size, size, size);
    m.w = (s128)unit;
    r.x = m.x;
    r.y = m.y;
    r.z = m.z;
    r.w = m.w;
}

static inline bool isZero(s128 v)
{
    u64 difference;
    s32 r;
    /* matching device: three single instructions, so the copies around the test can move between them. */
    __asm__("ppach %0,$0,%1" : "=r"(difference) : "r"(m2c_ee_pceqw(v, 0)));
    __asm__("nor %0,$0,%0" : "+r"(difference));
    __asm__("sltiu %0,%1,1" : "=r"(r) : "r"(difference));
    return r;
}

static inline bool isEmpty(const Name *name) { return isZero(name->lo) && isZero(name->hi); }

extern "C" void RollerHandleEntity_preDraw(RollerHandleEntity *self)
{
    self->position = transform(*(Matrix *)self->world, unit);
    f32 angle = self->angle;
    Matrix rotation = rotate(fromEuler(m2c_ee_vec4_bits(0.0f, angle + angle, 0.0f, 1.0f)));
    if (isEmpty(&self->parent)) {
        {
            Matrix r = *EntityTransform_makeMatrix(&self->transform) * rotation;
            Model_setMatrix(self->model, &r);
        }
        if (self->secondModel) {
            *(Matrix *)self->secondMatrix = *EntityTransform_makeMatrix(&self->transform);
            Model_setMatrix(self->secondModel, (Matrix *)self->secondMatrix);
        }
        *(Matrix *)self->world = *EntityTransform_makeMatrix(&self->transform);
    } else {
        Entity *source = entities_findByName(&self->parent);
        if (source) {
            Matrix m;
            Matrix_construct(&m);
            s32 found = source->getMatrix(quadword_fromText(&self->parentPoint), &m);
            /* matching device: the result goes through a word and only its low byte is tested. */
            if ((u8)found) {
                Matrix r = m * rotation;
                Model_setMatrix(self->model, &r);
                if (self->secondModel) {
                    Model_setMatrix(self->secondModel, &m);
                    *(Matrix *)self->secondMatrix = m;
                }
                *(Matrix *)self->world = m;
            } else {
                Diagonal zero, work;
                scaling(zero, work, 0.0f);
                (*(Matrix *)self->world).row[0].q = (s128)zero.x;
                (*(Matrix *)self->world).row[1].q = (s128)zero.y;
                (*(Matrix *)self->world).row[2].q = (s128)zero.z;
                (*(Matrix *)self->world).row[3].q = zero.w;
            }
        }
    }
    self->hit = false;
    self->trigger.on = self->trigger.next;
    self->touched = false;
    luaParam_setNamespaceFromEntity(self);
    f32 radius = luaParam_getNumber(D_0071BF50, 1.0f);
    for (s32 i = 0; i < 3; ++i) {
        Vec p = transform(*(Matrix *)self->secondMatrix, withW(scale(D_00745200[i], radius), 1.0f));
        collision_addSphere(4, (s128)p, TrapConfig_getNumber(D_00699A00, D_0071BF98) * radius, self, 0);
    }
    if (self->secondModel)
        SensorSet_submit(Model_getShapes(self->secondModel), self, -1, 0);
    if (self->model)
        SensorSet_submit(Model_getShapes(self->model), self, -1, 0);
    ModelCollision_submit(Model_getCollision(self->model), self);
    if (self->secondModel)
        ModelCollision_submit(Model_getCollision(self->secondModel), self);
    EntityStateMachine_preDraw(self->states);
}
