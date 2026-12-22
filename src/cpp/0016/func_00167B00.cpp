#include "common.h"

typedef int Words __attribute__((vector_size(16)));
typedef long Pair __attribute__((mode(V2DI)));

/* matching device: compare each byte directly against the zero register. */
static inline u128 zeroBytes(u128 v)
{
    u128 r;
    asm("pceqb %0,%1,$0" : "=r"(r) : "r"(v));
    return r;
}

/* True when all four words of a comparison are set. */
static inline s32 all(u128 mask)
{
    s32 result;
    /* matching device: reduce the inverted halfword mask to a single flag. */
    asm("ppach %0,$0,%1\n\tnot %0,%0\n\tsltiu %0,%0,1" : "=r"(result) : "r"(mask));
    return result;
}

/* Tests the bytes of a key which the pattern names; a zero byte in the pattern matches anything. */
static inline s32 matches(u128 key, u128 pattern)
{
    u128 used = zeroBytes(zeroBytes(pattern));
    u128 value;
    /* matching device: mask the key as an opaque step, which leaves the pattern load first. */
    asm("pand %0,%1,%2" : "=r"(value) : "r"(key), "r"(used));
    /* matching device: compare the words in the pattern's register. */
    asm("pceqw %0,%1,%0" : "+r"(pattern) : "r"(value));
    return all(pattern);
}

static inline u128 withW(u128 v, f32 w)
{
    Words zw;
    /* matching device: pack the new W word behind the old X and Z. */
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(v));
    zw = __builtin_mips5900_prot3w(zw);
    return (u128)__builtin_mips5900_pcpyld((Pair)zw, (Pair)v);
}

struct Name {
    char text[32] __attribute__((aligned(16)));
};
struct Matrix;
struct Handle {
    s16 index, serial;
    Handle() : index(-1), serial(-1) {}
};
struct Vector;
extern "C" {
void func_00441F40(Matrix *);
/* matching device: the definition takes a float vector; the raw quadword stays in a general register here. */
Matrix *func_00359E74(Matrix *, u128);
/* matching device: the definition takes a float vector; the raw quadword stays in a general register here. */
Matrix *func_004585E0(Matrix *, u128);
/* matching device: the definition takes pointers to the first rows. */
Matrix *func_00441F70(Matrix *, const Matrix *, const Matrix *);
/* matching device: the definition returns its first argument, which is not used here. */
void func_0016563C(void *, const Name *, const Matrix *);
void func_0049F284(Vector *, Handle *, const Handle &);
}
struct Matrix {
    u128 row[4];
    Matrix() { func_00441F40(this); }
    Matrix(const Matrix &m)
    {
        row[0] = m.row[0]; row[1] = m.row[1]; row[2] = m.row[2]; row[3] = m.row[3];
    }
};
static inline Matrix rotation(u128 q) { Matrix m; return *func_00359E74(&m, q); }
static inline Matrix scaling(u128 s) { Matrix m; return *func_004585E0(&m, s); }
static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix m;
    func_00441F70(&m, &a, &b);
    return m;
}

inline void *operator new(__SIZE_TYPE__, void *p) throw() { return p; }

struct Raw { s16 v[2]; };
static inline Raw create(Name name, const Matrix &world)
{
    Raw raw;
    func_0016563C(&raw, &name, &world);
    return raw;
}

struct Vector {
    Handle *start, *finish, *end;
    void push_back(const Handle &h)
    {
        if (finish != end) {
            new (finish) Handle(h);
            ++finish;
        } else {
            func_0049F284(this, finish, h);
        }
    }
};

struct Event {
    u128 key;
    u8 pad10[0x10];
    u128 position, rotation, scale;
    s32 state, count;
    u8 pad58[4];
    const Name *name;
};

extern "C" const u128 D_006CDCB0;
extern "C" Vector D_0063D710;

struct Effect {
    Handle handle;
    Effect(const Name *name, u128 position, u128 quat, u128 scale)
    {
        Matrix world = rotation(quat) * scaling(scale);
        world.row[3] = withW(position, 1.0f);
        *(Raw *)&handle = create(*name, world);
    }
};

extern "C" void func_00167B00(void *, const Event *event)
{
    if (matches(event->key, D_006CDCB0) && event->state == 0 && event->count > 0) {
        Effect effect(event->name, event->position, event->rotation, event->scale);
        D_0063D710.push_back(effect.handle);
    }
}
