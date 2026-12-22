// Queue an entry for an object: skip it when it is too far from the current reference object, else store the object's
// matrix scaled by the given size in X and Z.
/* matching device: -mvu0-use-vf1-vf31 enables the vector arithmetic. */
#include "common.h"

typedef float VecF __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));

/* matching device: name the constant vector register, so that the last row is stored straight from it. */
register VecF vz asm("vf0");

struct Matrix;

extern "C" {
extern void *D_0064943C;
extern const f32 D_0064AEE0;
/* matching device: the definitions use plain pointers and return the output matrix; the real types are used here. */
const VecF *func_002540CC(void *);
f32 func_004748AC(VecF, VecF);
void func_00441F40(Matrix *);
void func_00441F70(Matrix *, const Matrix *, const Matrix *);
}

struct Matrix {
    u128 x, y, z, w;
    Matrix() { func_00441F40(this); }
    Matrix(const Matrix &o)
    {
        /* matching device: read order of the rows; it decides where the last load is scheduled. */
        u128 c = o.z, d = o.w, a = o.x, b = o.y;
        x = a;
        y = b;
        z = c;
        w = d;
    }
};

struct Entry {
    s32 pad_0, key;
    f32 value;
    s32 pad_C;
    Matrix transform;

    void set(s32 k, const Matrix &t, f32 a)
    {
        key = k;
        value = a;
        transform = t;
    }
};
/* matching device: the definition returns an untyped pointer. */
extern "C" Entry *func_00285E0C(void);

static inline f32 square(f32 x) { return x * x; }

static inline u128 vec(f32 x, f32 y, f32 z, f32 w)
{
    Words xy, zw;
    /* matching device: pack the float bits in general registers. */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    /* matching device: pack the float bits in general registers. */
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw(zw, xy);
}

static inline bool tooFar(const u128 &position, void *reference)
{
    VecF p = *func_002540CC(reference);
    VecF d = __builtin_mips5900_vsub(15, p, (VecF)position, p);
    return func_004748AC(d, d) > square(D_0064AEE0);
}

// One component of the scale is kept in each row: subtracting a vector from itself clears the others.
static inline Matrix scaling(u128 scale)
{
    Matrix m;
    /* matching device: returning through a reference keeps the copy of the finished matrix. */
    Matrix &r = m;
    VecF s = (VecF)scale;
    r.x = (u128)__builtin_mips5900_vsub(14, s, s, s);
    r.y = (u128)__builtin_mips5900_vsub(13, s, s, s);
    r.z = (u128)__builtin_mips5900_vsub(11, s, s, s);
    r.w = (u128)vz;
    return r;
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix r;
    func_00441F70(&r, &a, &b);
    return r;
}

extern "C" void func_0028607C(const Matrix *object, s32 key, f32 size, f32 value)
{
    /* matching device: the reference is read before the matrix is copied. */
    void *reference = D_0064943C;
    Matrix m = *object;
    if (tooFar(m.w, reference))
        return;
    Entry *entry = func_00285E0C();
    if (entry)
        entry->set(key, m * scaling(vec(size, 1.0f, size, 0.0f)), value);
}
