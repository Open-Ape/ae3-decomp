/*
 * The camera whose picture is shown on a texture in the stage (SubCameraEntity). It moves by itself only when somebody has made it the
 * camera in use: then the second controller flies it around.
 */
#include "game/camera/sub_camera.h"
#include "game/screen/pad_input.h"
#include "m2c_ee_packed.h"

typedef simd::Floats Floats;
typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));

/* matching device: the constant 0, 0, 0, 1 of the vector unit under its own name. */
register Floats unit asm("vf0");

struct Matrix {
    simd::Vector rows[4];

    Matrix();
    Matrix(const Matrix &other)
    {
        rows[0].quad = other.rows[0].quad;
        rows[1].quad = other.rows[1].quad;
        rows[2].quad = other.rows[2].quad;
        rows[3].quad = other.rows[3].quad;
    }
    /* Copies a matrix and hands out two of its rows at the same time. */
    Matrix(const Matrix *other, Floats &x, Floats &z)
    {
        x = other->rows[0];
        rows[0].quad = (u128)x;
        rows[1].quad = other->rows[1].quad;
        z = other->rows[2];
        rows[2].quad = (u128)z;
        rows[3].quad = other->rows[3].quad;
    }
    Matrix &operator=(const Matrix &other)
    {
        rows[0].quad = other.rows[0].quad;
        rows[1].quad = other.rows[1].quad;
        rows[2].quad = other.rows[2].quad;
        rows[3].quad = other.rows[3].quad;
        return *this;
    }
};

struct PadInputs {
    PadInput first, second;
};

struct View;        /* what the stage is drawn with */

extern "C" {
extern View *D_0064943C;
extern PadInputs pads_states;

f32 fastSin(f32 angle);
f32 fastCos(f32 angle);
const Matrix *SceneCamera_getMatrix(View *self);                    /* from the stage to the camera */
u128 simd_Vector_make(f32 x, f32 y, f32 z, f32 w);             /* makes a vector */
u128 simd_withW(u128 vector, f32 w);                     /* the vector with another w */
Matrix *Matrix_fromQuaternion(Matrix *out, u128 rotation);          /* from a quaternion */
Matrix *Matrix_invert(Matrix *out, const Matrix *matrix);   /* the inverse */
Matrix *Matrix_multiply(Matrix *out, const Matrix *left, const Matrix *right);
}

static inline u128 makeVector(f32 x, f32 y, f32 z, f32 w)
{
    u128 xy = m2c_ee_ppacw_bits(y, x);
    u128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}

static inline Floats add(Floats a, Floats b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline Floats addTo(Floats a, Floats b) { return __builtin_mips5900_vadd(15, a, b, b); }
static inline Floats subtract(Floats a, Floats b) { return __builtin_mips5900_vsub(15, a, b, a); }
static inline Floats scale(Floats v, f32 factor) { return __builtin_mips5900_vmulf(15, v, factor, v); }

static inline Floats cross(Floats a, Floats b)
{
    return __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(a, b), b, a);
}

static inline Floats normalize(Floats v)
{
    Floats d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    d = __builtin_mips5900_vmulf(15, v, __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1)), d);
    return d;
}

static inline Floats withY(u128 v, f32 y)
{
    /* matching device: puts the bits of the number into the second lane. */
    Words low;
    asm("pextlw %0,%1,%2" : "=r"(low) : "r"(y), "r"(v));
    Pair high = __builtin_mips5900_pcpyud((Pair)v, (Pair)v);
    return (Floats)__builtin_mips5900_pcpyld(high, (Pair)low);
}

/* With 1 in w, as a position has it. */
static inline Floats asPosition(Floats v)
{
    /* matching device: puts the bits of 1.0 into the last lane. */
    Words high;
    asm("ppacw %0,%1,%2" : "=r"(high) : "r"(1.0f), "r"(v));
    high = __builtin_mips5900_prot3w(high);
    return (Floats)__builtin_mips5900_pcpyld((Pair)high, (Pair)v);
}

static inline Floats transform(const Matrix &m, Floats v)
{
    Floats a = __builtin_mips5900_vmulbc(15, (Floats)m.rows[0].quad, v, 1, v);
    a = __builtin_mips5900_vmaddbc(15, a, (Floats)m.rows[1].quad, v, 2, v);
    a = __builtin_mips5900_vmaddbc(15, a, (Floats)m.rows[2].quad, v, 4, v);
    return __builtin_mips5900_vmaddbc(15, a, (Floats)m.rows[3].quad, v, 8, v);
}

static inline Matrix fromQuaternion(u128 rotation)
{
    Matrix m;
    return Matrix(*Matrix_fromQuaternion(&m, rotation));
}

static inline Matrix rotateAround(Floats axis, f32 angle)
{
    Matrix m;
    angle *= 0.5f;
    f32 sine = fastSin(angle);
    axis = scale(axis, sine);
    f32 cosine = fastCos(angle);
    m = fromQuaternion(simd_withW((u128)axis, cosine));
    return Matrix(m);
}

static inline Matrix rotateAroundY(f32 angle)
{
    Matrix m;
    f32 sine = fastSin(angle);
    f32 cosine = fastCos(angle);
    u128 x = makeVector(cosine, 0.0f, -sine, 0.0f);
    u128 y = simd_Vector_make(0.0f, 1.0f, 0.0f, 0.0f);
    u128 z = simd_Vector_make(sine, 0.0f, cosine, 0.0f);
    u128 w = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    m.rows[0].quad = x;
    m.rows[1].quad = y;
    m.rows[2].quad = z;
    m.rows[3].quad = w;
    return Matrix(m);
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix product;
    Matrix_multiply(&product, &a, &b);
    return product;
}

static inline bool isHeld(const PadInput &pad, u32 buttons)
{
    return (pad.held & buttons) != 0;
}

/*
 * The second controller flies the camera through the stage. The left stick moves it over the ground, always by 2 in a frame however far
 * the stick is pushed; R1 raises it and R2 lowers it by 2.5. The right stick turns it: at most 2 degrees in a frame to the sides, and
 * 1.5 up and down. The new target is 1.4 in front of the eye.
 */
void SubCamera::step()
{
    SubCamera *self = this;
    if (cameras_getCurrent() != self)
        return;

    PadInputs *pads = &pads_states;
    Floats eye = asPosition((Floats)self->eye.quad);
    Floats target = asPosition((Floats)self->target.quad);
    Floats ray = normalize(subtract(target, eye));
    u128 direction;
    Floats right, backwards;
    /* matching device: the inverse is made inside the argument, so that its place on the stack is that of retail. */
    Matrix view(({
        const Matrix *toCamera = SceneCamera_getMatrix(D_0064943C);
        Matrix inverse;
        /* matching device: the direction is copied between the constructor and the call. */
        register Matrix *out asm("$4") = &inverse;
        register const Matrix *in asm("$5") = toCamera;
        asm("" : "+r"(in), "=r"(direction));
        direction = (u128)ray;
        asm("" : "+r"(in));
        Matrix_invert(out, in);
    }), right, backwards);
    Floats wish = subtract(scale(right, pads->second.left.x), scale(backwards, pads->second.left.y));
    Floats move = scale(normalize(withY((u128)wish, 0.0f)), 2.0f);
    Matrix turn = rotateAround(cross(ray, (Floats)makeVector(0.0f, 1.0f, 0.0f, 0.0f)), pads->second.right.y * 0.02617993578f)
                * rotateAroundY(-pads->second.right.x * 0.03490658104f);

    f32 climb = isHeld(pads->second, PAD_R1) ? 2.5f : isHeld(pads->second, PAD_R2) ? -2.5f : 0.0f;
    u128 zero = 0;
    Floats next = add(add(eye, move), withY(zero, climb));
    /* matching device: more uses of the movement and of the camera, which decide what is kept in the saved registers. */
    asm("" : "+j"(next) : "X"(move), "r"(self));
    asm("" : "+r"(self));
    Floats ahead = normalize(transform(turn, (Floats)direction));
    self->eye = asPosition(next);
    /* matching device: the sum is made in vf1. */
    register Floats reach asm("vf1") = addTo(next, scale(ahead, 1.4f));
    asm("" : "+j"(reach));
    self->target = asPosition(reach);
}

extern "C" SubCamera *SubCamera_create(const simd::Octaword &name)
{
    SubCamera *camera = new SubCamera(name);
    cameras_add(camera);
    return camera;
}

void SubCamera::beforeView()
{
}

SubCamera::~SubCamera()
{
}
