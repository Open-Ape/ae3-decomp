/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector operations and the constant vector in vf0. */
#include "common.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
/* matching device: use the architectural VU constant vector. */
register Vec unit asm("vf0");

struct Matrix;
extern "C" {
void Matrix_construct(Matrix *);
Matrix *Matrix_multiply(Matrix *, const Matrix *, const Matrix *);
s128 simd_Vector_make(f32, f32, f32, f32);
f32 fastSin(f32);
f32 fastCos(f32);
}

struct Matrix {
    s128 x, y, z, w;
    Matrix() { Matrix_construct(this); }
    Matrix(const Matrix &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
    Matrix &operator=(const Matrix &m)
    {
        x = m.x;
        y = m.y;
        z = m.z;
        w = m.w;
        return *this;
    }
};

/* The object layout follows DummyMonkeyEntity_update, which calls this function while the object is idle. */
struct Model {
    u8 pad[0x40];
    s128 position, direction;
    u8 pad60[0x41];
    u8 active;
};
struct Object {
    u8 pad[0x110];
    Model model;
    u8 pad1C0[0x36C];
    f32 time;
};

extern "C" {
extern f32 game_pictureTime;
/* matching device: the point is passed on in the first argument and the result is tested as a byte flag. */
bool monkey_isWater(s128);
f32 monkey_getWaterHeight(s128);
void Puppet_setPosition(Model *, const s128 *);
/* matching device: the returned status is not used here. */
void Puppet_setMatrix(Model *, const Matrix *);
}

static inline s128 pack(f32 x, f32 y, f32 z, f32 w)
{
    Words xy;
    s128 zw;
    /* matching device: pair the float lanes without conversion; the two result types keep the pairs in order. */
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    return (s128)__builtin_mips5900_ppacw((Words)zw, xy);
}

static inline s128 setY(s128 v, f32 y)
{
    s128 lo;
    /* matching device: insert the height between the X and Z lanes. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), lo);
}

static inline Vec unitY()
{
    /* The two masked operations define all four lanes. */
    Vec v;
    v = __builtin_mips5900_vsub(13, unit, unit, v);
    return __builtin_mips5900_vaddbc(2, unit, unit, 8, v);
}

static inline Vec cross(Vec a, Vec b)
{
    return __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(a, b), b, a);
}

static inline Vec normalize(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 q = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    return __builtin_mips5900_vmulf(15, v, q, v);
}

/* matching device: both rotations keep the local matrix and the returned copy in distinct slots. */
static inline Matrix rotationX(f32 a)
{
    Matrix m;
    f32 s = fastSin(a);
    f32 c = fastCos(a);
    s128 x = pack(1.0f, 0.0f, 0.0f, 0.0f), y = simd_Vector_make(0.0f, c, s, 0.0f), z = simd_Vector_make(0.0f, -s, c, 0.0f),
         w = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    m.x = x;
    m.y = y;
    m.z = z;
    m.w = w;
    return Matrix(m);
}

static inline Matrix rotationZ(f32 a)
{
    Matrix m;
    f32 s = fastSin(a);
    f32 c = fastCos(a);
    s128 x = pack(c, s, 0.0f, 0.0f), y = simd_Vector_make(-s, c, 0.0f, 0.0f), z = simd_Vector_make(0.0f, 0.0f, 1.0f, 0.0f),
         w = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    m.x = x;
    m.y = y;
    m.z = z;
    m.w = w;
    return Matrix(m);
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix m;
    Matrix_multiply(&m, &a, &b);
    return m;
}

static inline bool noGround(s128 position)
{
    return !monkey_isWater(position);
}

static inline void setPosition(Model *model, const s128 &position)
{
    Puppet_setPosition(model, &position);
}

/* Floats the model above the ground: bobs its height and sways it around the X and Z axes. */
extern "C" void DummyMonkeyEntity_floatOnWater(Object *self)
{
    Model *model = &self->model;
    s128 position = self->model.position;
    if (noGround(position))
        return;

    self->time += game_pictureTime;
    f32 ground = monkey_getWaterHeight(position);
    position = setY(position, ground - (fastSin(self->time * 3.1f) + 2.1f) * 1.3f);

    Matrix pose;
    Vec up = unitY();
    s128 front = self->model.direction;
    pose.z = front;
    pose.w = position;
    pose.y = (s128)up;
    Vec side = normalize(cross(up, (Vec)front));
    pose.x = (s128)side;
    pose = pose * rotationX(fastSin(self->time * 2.9f) * 0.2f);
    pose = pose * rotationZ(fastSin(self->time * 2.1f) * 0.2f);

    setPosition(model, position);
    self->model.active = 0;
    Puppet_setMatrix(model, &pose);
}
