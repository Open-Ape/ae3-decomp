#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 enables the vector arithmetic. */
typedef float Vec __attribute__((vector_size(16)));

struct Matrix;
extern "C" void Matrix_construct(Matrix *);
struct Matrix {
    s128 x, y, z, w;
    Matrix() { Matrix_construct(this); }
};

/* Layout inferred from the integration steps and the two speed limits. */
struct Body {
    Vec rotation, position;
    s128 pad20[4];
    Matrix inertia;
    Vec spin, spinRate, velocity, angular, spinForce, force;
    f32 mass, spinLimit, speedLimit;
};

extern "C" {
void RigidBody_getMatrix(const Body *, Matrix *);
Matrix *Matrix_multiply(Matrix *, const Matrix *, const Matrix *);
}

static inline Vec add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline Vec mul(Vec a, Vec b) { return __builtin_mips5900_vmul(15, a, b, a); }
static inline Vec scale(Vec a, f32 f) { return __builtin_mips5900_vmulf(15, a, f, a); }

static inline f32 length(Vec v)
{
    Vec sum = __builtin_mips5900_vmul(15, v, v, v);
    sum = __builtin_mips5900_vaddbc(11, sum, sum, 2, sum);
    sum = __builtin_mips5900_vaddbc(15, sum, sum, 4, sum);
    f32 x;
    /* matching device: read the low word as a scalar. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(sum));
    return __builtin_sqrtf(x);
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix m;
    Matrix_multiply(&m, &a, &b);
    return m;
}

typedef int v4si __attribute__((vector_size(16)));

static inline Matrix transpose(const Matrix &a)
{
    Matrix m;
    s128 xy = (s128)__builtin_mips5900_pextlw((v4si)a.y, (v4si)a.x);
    s128 xy2 = (s128)__builtin_mips5900_pextuw((v4si)a.y, (v4si)a.x);
    s128 zw = (s128)__builtin_mips5900_pextlw((v4si)a.w, (v4si)a.z);
    s128 zw2 = (s128)__builtin_mips5900_pextuw((v4si)a.w, (v4si)a.z);
    m.x = m2c_ee_pcpyld(zw, xy);
    m.y = m2c_ee_pcpyud(xy, zw);
    m.z = m2c_ee_pcpyld(zw2, xy2);
    m.w = m2c_ee_pcpyud(xy2, zw2);
    return m;
}

static inline Vec rotate(const Matrix &m, Vec v)
{
    Vec a = __builtin_mips5900_vmulbc(15, (Vec)m.x, v, 1, (Vec)m.x);
    a = __builtin_mips5900_vmaddbc(15, a, (Vec)m.y, v, 2, (Vec)m.y);
    return __builtin_mips5900_vmaddbc(15, a, (Vec)m.z, v, 4, (Vec)m.z);
}

static inline bool longer(Vec v, f32 limit, f32 &size)
{
    size = length(v);
    return size > limit;
}

/* Turns the forces of this frame into speed and spin, not faster than the limits allow; called once per frame before
 * the body moves. */
extern "C" void RigidBody_updateVelocities(Body *self, f32 dt)
{
    self->velocity = add(self->velocity, scale(self->force, dt));
    self->spin = add(self->spin, scale(self->spinForce, dt));

    f32 size;
    if (longer(self->velocity, self->speedLimit, size))
        self->velocity = scale(self->velocity, self->speedLimit / size);
    f32 limit = self->spinLimit * self->mass;
    if (longer(mul(self->spin, (Vec)m2c_ee_vec4_bits(1.0f, 0.0f, 1.0f, 0.0f)), limit, size))
        self->spin = scale(self->spin, limit / size);
    /* The zero is stored as one quadword: a vector constant crashes this compiler. */
    if (length(self->spin) < 0.1f)
        *(s128 *)&self->spin = 0;
    self->spinRate = scale(self->spin, 1.0f / self->mass);

    Matrix unused;
    Matrix turn;
    RigidBody_getMatrix(self, &turn);
    turn.w = m2c_ee_vec4_bits(0.0f, 0.0f, 0.0f, 1.0f);
    Matrix back = transpose(turn);
    Matrix world = turn * self->inertia * back;
    self->angular = rotate(world, self->velocity);
}
