/* matching device: -mvu0-use-vf1-vf31 enables VU0 register allocation. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));

/* matching device: vf0 supplies the constant vector (0, 0, 0, 1). */
register Vec unit asm("vf0");

struct Vector { Vec v; };
struct Name { u128 lo, hi; };
struct Result { s16 index, id; };
struct Matrix {
    u128 x, y, z, pos;
    Matrix();
};

/* Layouts inferred from the approach, the turn and the final placement. */
struct Model { u8 pad[0x40]; Vector position; };
struct Missile {
    void *unused;
    Model *model;
    u8 pad8[8];
    f32 roll, rollSpeed, turnSpeed, speed;
    Matrix frame;
    Vector target;
};

extern "C" {
extern f32 game_pictureTime;
extern const Name D_006D2430;
Result *effects_playAt(Result *, const Name *, Vec);
u128 approachDirection(const Vector *, const Vector *, f32);
s32 enemy_ActionMachine_dispatch(void *, s32);
Vec flyingAttack_findGround(const u128 *);
void Puppet_setMatrix(Model *, const Matrix *);
void Puppet_setPosition(Model *, const Vector *);
s32 Puppet_getMarkMatrixByName(Model *, const Name *, Matrix *);
Matrix *Matrix_fromQuaternion(Matrix *, Vec);
f32 fastSin(f32);
f32 fastCos(f32);
Matrix *Matrix_multiply(Matrix *, const Matrix *, const Matrix *);
s128 simd_Vector_make(f32, f32, f32, f32);
const Name *enemy_getCenterMarkName();
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix result;
    Matrix_multiply(&result, &a, &b);
    return result;
}

static inline Vec add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline Vec sub(Vec a, Vec b) { return __builtin_mips5900_vsub(15, a, b, a); }
static inline Vec scale(Vec v, f32 k)
{
    Vec result = __builtin_mips5900_vmulf(15, v, k, v);
    return result;
}

static inline Vec sum(Vec d)
{
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    return __builtin_mips5900_vaddbc(15, d, d, 4, d);
}

static inline f32 dot(Vec a, Vec b)
{
    f32 result;
    /* matching device: extract the low word of the sum. */
    asm("sll %0,%1,0" : "=r"(result) : "r"(sum(__builtin_mips5900_vmul(15, a, b, a))));
    return result;
}

/* The result reuses the squared length. */
static inline Vec normalized(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, v, inv, d);
    return d;
}

/* The result replaces the input vector. */
static inline Vec unitVector(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    v = __builtin_mips5900_vmulf(15, v, inv, v);
    return v;
}

static inline Vec cross(Vec a, Vec b)
{
    return __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(a, b), b, a);
}

/* Replaces the W lane while keeping X, Y and Z. */
static inline Vec withW(Vec v, f32 w)
{
    Words zw;
    /* matching device: pack Z with W in a general register before copying X and Y. */
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(v));
    zw = __builtin_mips5900_prot3w(zw);
    return (Vec)__builtin_mips5900_pcpyld((Pair)zw, (Pair)v);
}

static inline u128 pack(f32 x, f32 y, f32 z, f32 w)
{
    Words xy, zw;
    /* matching device: form the two pairs in integer registers before the final vector pack. */
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw(zw, xy);
}

/* The rotation that turns one unit vector into the other. */
static inline Vec between(Vec from, Vec to)
{
    f32 s = dot(from, to) + 1.0f;
    s = __builtin_sqrtf(s + s);
    return withW(scale(cross(from, to), 1.0f / s), s * 0.5f);
}

static inline Matrix toMatrix(Vec q)
{
    Matrix m;
    return *Matrix_fromQuaternion(&m, q);
}

static inline Matrix rotationY(f32 angle)
{
    Matrix m;
    f32 s = fastSin(angle);
    f32 c = fastCos(angle);
    u128 x = pack(c, 0.0f, -s, 0.0f);
    u128 y = (u128)simd_Vector_make(0.0f, 1.0f, 0.0f, 0.0f);
    u128 z = (u128)simd_Vector_make(s, 0.0f, c, 0.0f);
    u128 pos = (u128)simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    m.x = x;
    m.y = y;
    m.z = z;
    m.pos = pos;
    return Matrix(m);
}

/* Flies the spinning puppet toward its target each frame; when less than one step remains, it plays a smoke effect on
 * the ground and requests completion. */
extern "C" s32 enemy_FlyingAttack_updateBusy(Missile *self, void *task)
{
    self->roll += self->rollSpeed * game_pictureTime;
    if (self->roll > 3.1415927f)
        self->roll -= 6.2831855f;

    Vector direction;
    direction.v = sub(self->target.v, self->model->position.v);
    f32 delta = game_pictureTime;
    f32 step = self->speed * delta;
    if (__builtin_sqrtf(dot(direction.v, direction.v)) < step) {
        Matrix m;
        Puppet_getMarkMatrixByName(self->model, enemy_getCenterMarkName(), &m);
        Result result;
        Name name, copy;
        copy = D_006D2430;
        name = copy;
        Result *out = &result;
        effects_playAt(out, &name, flyingAttack_findGround(&m.pos));
        enemy_ActionMachine_dispatch(task, 2);
    }
    direction.v = normalized(direction.v);
    Matrix *frame = &self->frame;
    Model *model = self->model;
    Vector position;
    position.v = add(model->position.v, scale(direction.v, step));
    Puppet_setPosition(model, &position);

    f32 turn = self->turnSpeed * game_pictureTime;
    Vector up;
    up.v = unitVector((Vec)self->frame.y);
    u128 turned = approachDirection(&up, &direction, turn);
    self->frame = toMatrix(between(normalized((Vec)self->frame.y), (Vec)turned)) * *frame * rotationY(self->roll);
    Matrix placed = self->frame;
    Vec point = withW(self->model->position.v, 1.0f);
    placed.pos = (u128)point;
    Puppet_setMatrix(self->model, &placed);
    return 0;
}
