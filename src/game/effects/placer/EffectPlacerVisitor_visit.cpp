/* A function of placer.cpp in a file of its own: it does not match next to the others yet. */
#include "common.h"

typedef int VecWords __attribute__((vector_size(16)));
typedef long VecPairs __attribute__((mode(V2DI)));

/* matching device: compares each byte with the register that is always zero. */
static inline u128 zeroBytes(u128 v)
{
    u128 r;
    asm("pceqb %0,%1,$0" : "=r"(r) : "r"(v));
    return r;
}

/* 1 if all four words of a comparison are ones. */
static inline s32 allEqual(u128 equal)
{
    s32 result;
    /* matching device: the four words as one flag. */
    asm("ppach %0,$0,%1\n\tnot %0,%0\n\tsltiu %0,%0,1" : "=r"(result) : "r"(equal));
    return result;
}

/* 1 if the name begins with this text; what follows does not count. */
static inline s32 beginsWith(u128 name, u128 text)
{
    u128 used = zeroBytes(zeroBytes(text));
    u128 beginning;
    /* matching device: a step that the compiler does not look into; it leaves the load of the text in front. */
    asm("pand %0,%1,%2" : "=r"(beginning) : "r"(name), "r"(used));
    /* matching device: compares in the register of the text. */
    asm("pceqw %0,%1,%0" : "+r"(text) : "r"(beginning));
    return allEqual(text);
}

static inline u128 withW(u128 v, f32 w)
{
    VecWords high;
    /* matching device: packs the new w beside z. */
    asm("ppacw %0,%1,%2" : "=r"(high) : "r"(w), "r"(v));
    high = __builtin_mips5900_prot3w(high);
    return (u128)__builtin_mips5900_pcpyld((VecPairs)high, (VecPairs)v);
}

/* The types of this function: a name of 32 letters, a matrix, the EffectHandle and the list of them, and the place of the stage.
 * (See simd::Octaword, Matrix in geometry.h, EffectHandle in emitter.h and StageObject in stage_object.h.) */
/* matching device: with the types of the headers the copies come out in another order. */
struct LongName {
    char text[32] __attribute__((aligned(16)));
};
struct Matrix;
struct EffectHandle {
    s16 slot, serial;
    EffectHandle() : slot(-1), serial(-1) {}
};
struct EffectHandleList;
extern "C" {
void Matrix_construct(Matrix *);
Matrix *Matrix_fromQuaternion(Matrix *, u128 quaternion);       /* a turn as a matrix */
Matrix *matrix_setScaling(Matrix *, u128 scale);            /* a size as a matrix */
Matrix *Matrix_multiply(Matrix *, const Matrix *, const Matrix *);
void effects_playWithMatrix(void *out, const LongName *name, const Matrix *);
void EffectHandleList_insert(EffectHandleList *, EffectHandle *, const EffectHandle &);
}
struct Matrix {
    u128 row[4];
    Matrix() { Matrix_construct(this); }
    Matrix(const Matrix &m)
    {
        row[0] = m.row[0]; row[1] = m.row[1]; row[2] = m.row[2]; row[3] = m.row[3];
    }
};
static inline Matrix rotation(u128 quaternion) { Matrix m; return *Matrix_fromQuaternion(&m, quaternion); }
static inline Matrix scaling(u128 scale) { Matrix m; return *matrix_setScaling(&m, scale); }
static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix m;
    Matrix_multiply(&m, &a, &b);
    return m;
}

inline void *operator new(__SIZE_TYPE__, void *place) throw() { return place; }

struct RawHandle { s16 numbers[2]; };
static inline RawHandle play(LongName name, const Matrix &world)
{
    RawHandle handle;
    effects_playWithMatrix(&handle, &name, &world);
    return handle;
}

struct EffectHandleList {
    EffectHandle *start, *finish, *limit;
    void append(const EffectHandle &handle)
    {
        if (finish != limit) {
            new (finish) EffectHandle(handle);
            ++finish;
        } else {
            EffectHandleList_insert(this, finish, handle);
        }
    }
};

struct StageObject {
    u128 name;                  /* 0x00: its first 16 letters */
    u8 unknown_10[0x10];
    u128 center, rotation, size;    /* 0x20 */
    s32 shape, valueCount;      /* 0x50 */
    u8 unknown_58[4];
    const LongName *values;     /* 0x5C */
};

extern "C" const u128 D_006CDCB0;           /* "fx_" */
extern "C" EffectHandleList placedEffects;

/* A started effect. */
struct PlacedEffect {
    EffectHandle handle;
    PlacedEffect(const LongName *name, u128 position, u128 quaternion, u128 scale)
    {
        Matrix world = rotation(quaternion) * scaling(scale);
        world.row[3] = withW(position, 1.0f);
        *(RawHandle *)&handle = play(*name, world);
    }
};

/* Called for each place of the stage: if it is one for an effect, starts it there, turned and in the size of the place. */
extern "C" void EffectPlacerVisitor_visit(void *, const StageObject *object)
{
    if (beginsWith(object->name, D_006CDCB0) && object->shape == 0 && object->valueCount > 0) {
        PlacedEffect effect(object->values, object->center, object->rotation, object->size);
        placedEffects.append(effect.handle);
    }
}
