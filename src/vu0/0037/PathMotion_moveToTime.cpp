#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: -mvu0-use-vf1-vf31 makes the unit vector available in vf0. */
register v4sf unit asm("vf0");

struct Matrix {
    s128 row[4];
};

/* The translation keeps its last row as a float vector. */
struct Rows {
    s128 x, y, z;
    v4sf w;

    Rows() {}
    Rows(const Rows &m)
    {
        x = m.x;
        y = m.y;
        z = m.z;
        w = m.w;
    }
};

/* One sample of an animated transform. */
struct Transform {
    f32 position[4], rotation[4], scale[4];
};

/* Only the slots called below are known. */
struct Sampler {
    virtual ~Sampler();
    virtual void unk8();
    virtual void unkC();
    virtual void unk10();
    virtual void unk14();
    virtual void unk18();
    virtual void sample(f32 time, Transform *out, s32 parts);
};

struct SamplerHolder {
    Sampler *sampler;

    ~SamplerHolder() { delete sampler; }
};

/* Inferred from the stores below. */
struct Object {
    u8 pad0[0x50];
    Matrix matrix;
    u8 pad90[0x20];
    void *source;
    u8 padB4[12];
    u128 position;
    u8 padD0[0x50];
    f32 time;
};

extern "C" {
/* matching device: the matched definition takes the source as a u32; it is passed on unchanged here, and
 * throw() keeps the exception cleanup of operator new out. */
void I3dMotionHandle_construct(SamplerHolder *, void *) throw();
void Matrix_construct(void *);
/* matching device: the matched C definition works on v4sf pointers and also returns the result pointer. */
void Matrix_multiply(Matrix *, const Rows *, const Matrix *);
/* matching device: the matched definition takes the quaternion as v4sf; the register is the same. */
Matrix *Matrix_fromQuaternion(Matrix *, u128);
}

static inline Rows translation(u128 position)
{
    Rows m;
    Matrix_construct(&m);
    /* The two masked moves define all four lanes. */
    v4sf w;
    w = __builtin_mips5900_vmove(7, (v4sf)position, w);
    w = __builtin_mips5900_vmove(8, unit, w);
    v2di zero = (v2di)(s128)0;
    v2di last = __builtin_mips5900_pcpyud(zero, (v2di)__builtin_mips5900_prot3w((v4si)unit));
    v2di y = __builtin_mips5900_pcpyud(last, zero);
    v4si x = __builtin_mips5900_prot3w((v4si)y);
    v4si z = __builtin_mips5900_prot3w(x);
    m.w = w;
    m.x = (s128)x;
    m.y = (s128)y;
    m.z = (s128)z;
    return Rows(m);
}

static inline Matrix rotation(u128 quaternion)
{
    Matrix m;
    Matrix_construct(&m);
    return *Matrix_fromQuaternion(&m, quaternion);
}

static inline Matrix operator*(const Rows &a, const Matrix &b)
{
    Matrix r;
    Matrix_construct(&r);
    Matrix_multiply(&r, &a, &b);
    return r;
}

static inline v4si pack(f32 low, f32 high)
{
    v4si pair;
    /* matching device: pack two scalar lanes without a memory round trip. */
    asm("ppacw %0,%1,%2" : "=r"(pair) : "r"(high), "r"(low));
    return pair;
}

static inline u128 load(const f32 *v)
{
    v4si xy = pack(v[0], v[1]);
    v4si zw = pack(v[2], v[3]);
    return (u128)__builtin_mips5900_ppacw(zw, xy);
}

/* Moves the object to the given time of its animation: samples it and rebuilds the matrix. */
extern "C" void PathMotion_moveToTime(Object **self, f32 time)
{
    Transform sampled;
    SamplerHolder *holder = (SamplerHolder *)operator new(sizeof(SamplerHolder));
    I3dMotionHandle_construct(holder, (*self)->source);
    holder->sampler->sample(time, &sampled, 0x111);
    delete holder;

    Object *object = *self;
    u128 position = load(sampled.position);
    u128 quaternion = load(sampled.rotation);
    object->matrix = translation(position) * rotation(quaternion);
    (*self)->time = time;
    (*self)->position = position;
}
