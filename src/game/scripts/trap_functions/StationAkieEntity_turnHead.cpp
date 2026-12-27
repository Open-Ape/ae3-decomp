/* Spine, neck and head turn by the angle to the player. It stands beside trap_functions.cpp because the inline functions there
 * have other names for the same vectors. */
#include "game/scripts/travel_station.h"

typedef int Words __attribute__((vector_size(16)));

/* matching device: a class around the number, so that each row of a matrix is made at once. */
struct Row {
    u128 quad;

    Row() {}
    Row(u128 value) { quad = value; }
};

struct Matrix {
    Row rows[4];

    Matrix();
};

extern "C" {
s128 simd_Vector_make(f32 x, f32 y, f32 z, f32 w);
f32 fastSin(f32 angle);
f32 fastCos(f32 angle);
void Matrix_multiply(Matrix *out, const Matrix *a, const Matrix *b);
void *Puppet_getAnimator(Puppet *puppet);
Matrix *Animator_getLocalMtxArray(void *animator);      /* the matrices of the bones, each in the space of its parent */
void Animator_onLocalMtxChanged(void *animator);         /* they have changed */
}

static inline u128 vectorOf(f32 x, f32 y, f32 z, f32 w)
{
    Words xy;
    u128 zw;
    /* matching device: pack pairs of floats without a conversion. */
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw((Words)zw, xy);
}

static inline Matrix rotationY(f32 angle)
{
    Matrix m;
    f32 s = fastSin(angle);
    f32 c = fastCos(angle);
    u128 x = vectorOf(c, 0.0f, -s, 0.0f), y = simd_Vector_make(0.0f, 1.0f, 0.0f, 0.0f), z = simd_Vector_make(s, 0.0f, c, 0.0f),
         w = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    m.rows[0].quad = x;
    m.rows[1].quad = y;
    m.rows[2].quad = z;
    m.rows[3].quad = w;
    return Matrix(m);
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix r;
    Matrix_multiply(&r, &a, &b);
    return r;
}

void StationAkieEntity::turnHead()
{
    void *animator = Puppet_getAnimator(puppet);
    Matrix *bones = Animator_getLocalMtxArray(animator);
    if (spine >= 0)
        bones[spine] = bones[spine] * rotationY(turn * 0.99999994f);
    if (neck >= 0)
        bones[neck] = bones[neck] * rotationY(turn * 1.3333333f);
    if (head >= 0)
        bones[head] = bones[head] * rotationY(turn);
    Animator_onLocalMtxChanged(animator);
}
