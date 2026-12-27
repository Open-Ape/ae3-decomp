/* matching device: -mvu0-use-vf1-vf31 for the position blend and scale. */
#include "common.h"
#include "name_compare.h"
#include "m2c_ee_packed.h"

typedef float v4sf __attribute__((vector_size(16)));

/* Names occupy two quadwords. */
struct Name {
    s128 lo, hi;
    bool operator==(const Name &rhs) const { return sameName(lo, rhs.lo) && sameName(hi, rhs.hi); }
};

struct Matrix { s128 row[4]; };

extern "C" {
void Matrix_construct(Matrix *);
Matrix *Matrix_multiply(Matrix *dst, const Matrix *a, const Matrix *b);
s128 simd_Vector_make(f32 x, f32 y, f32 z, f32 w);
}

/* matching device: vf0 supplies the constant (0, 0, 0, 1). */
register v4sf unit asm("vf0");

static inline s128 raw(v4sf v) { return (s128)v; }
static inline s128 Add(s128 a, s128 b) { return raw(__builtin_mips5900_vadd(15, (v4sf)a, (v4sf)b, (v4sf)a)); }
static inline s128 Sub(s128 a, s128 b) { return raw(__builtin_mips5900_vsub(15, (v4sf)a, (v4sf)b, (v4sf)a)); }
static inline s128 Mul(s128 v, f32 s) { return raw(__builtin_mips5900_vmulf(15, (v4sf)v, s, (v4sf)v)); }

/* Set the diagonal to (k, k, k, 1). */
static inline Matrix Scale(f32 k)
{
    Matrix m;
    Matrix_construct(&m);
    v4sf s = (v4sf)simd_Vector_make(k, k, k, 0.0f);
    m.row[0] = raw(__builtin_mips5900_vsub(14, s, s, s));
    m.row[1] = raw(__builtin_mips5900_vsub(13, s, s, s));
    m.row[2] = raw(__builtin_mips5900_vsub(11, s, s, s));
    m.row[3] = raw(unit);
    return Matrix(m);
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix r;
    Matrix_construct(&r);
    Matrix_multiply(&r, &a, &b);
    return r;
}

static inline s128 Unit(s128 v)
{
    v4sf d = __builtin_mips5900_vmul(15, (v4sf)v, (v4sf)v, (v4sf)v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    d = __builtin_mips5900_vmulf(15, (v4sf)v, __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1)), (v4sf)v);
    return raw(d);
}

/* Field names inferred from the position blend and effect parameters. */
struct Entity {
    u8 pad0[0x30];
    s128 position;
    u8 pad40[0x440 - 0x40];
    Name key;
    u8 pad460[0x9F0 - 0x460];
    Matrix transform;
};
struct Target {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual s32 matrix(s128, Matrix *);
};
struct Params {
    s32 variant, kind;
    Name **names;
    f32 value;
    Matrix transform;
    Params(s32 mode, s32 type, Name **list, f32 v, const Matrix &m)
        : variant(mode), kind(type), names(list), value(v), transform(m) {}
};

extern "C" {
extern const Name D_007163F0, D_00716410;
extern const s128 D_00716430;
extern const char D_00716440[], D_007160F8[], D_00716450[], D_00716460[], D_00716470[];
extern const char D_00716480[], D_007162B0[], D_00716490[], D_007164A0[], D_007164B0[];
extern s32 D_0064991C;
Target *getPlayer();
void luaParam_setNamespaceFromName(const Name &);
void luaParam_getName(Name *, const char *, const char *);
s32 luaParam_getInteger(const char *, s32);
f32 luaParam_getNumber(const char *, f32);
void *PieceEntity_create(const Params *, s128, s128);
}

/* Replace the W lane by one and keep XYZ. */
static inline s128 Point(s128 v)
{
    s128 zw = m2c_ee_ppacw_bits(1.0f, v);
    return m2c_ee_pcpyld(m2c_ee_prot3w(zw), v);
}

/* Makes the pieces of a broken object as its piece description says; they fly away from the right hand of the player,
 * twice as fast in costume 1. */
extern "C" void BreakableEntity_createPieces(Entity *self)
{
    if (!getPlayer())
        return;

    {
        Name source = self->key;
        luaParam_setNamespaceFromName(source);
    }
    Name key;
    luaParam_getName(&key, D_00716440, D_007160F8);
    Name first;
    first = D_007163F0;
    Name other, second;
    bool same = key == first;
    s32 variant = 0;
    if (!same) {
        luaParam_getName(&other, D_00716440, D_007160F8);
        second = D_00716410;
        variant = sameName(other.lo, second.lo) && sameName(other.hi, second.hi);
    }

    s32 kind = luaParam_getInteger(D_00716450, 0);
    Name a, b, c;
    luaParam_getName(&a, D_00716460, D_007160F8);
    {
        /* matching device: the text is written straight to its argument register. The compiler then forms the low half of its
           address before the copy of the group argument. */
        register const char *text asm("a1") = D_00716470;
        luaParam_getName(&b, text, D_007160F8);
    }
    luaParam_getName(&c, D_00716480, D_007160F8);
    f32 height = luaParam_getNumber(D_007162B0, 0.0f);
    f32 value = luaParam_getNumber(D_00716490, 10.0f);
    f32 scale = luaParam_getNumber(D_007164A0, 1.0f);
    f32 speed = luaParam_getNumber(D_007164B0, 1.0f);
    f32 factor = 1.0f;
    if (D_0064991C == 1)
        factor = 2.0f;

    Matrix target;
    Matrix_construct(&target);
    getPlayer()->matrix(D_00716430, &target);
    s128 origin = Point(Add(self->position, m2c_ee_vec4_bits(0.0f, height, 0.0f, 0.0f)));
    s128 start = Add(Mul(origin, 0.3f), Mul(target.row[3], 0.7f));
    s128 velocity = Mul(Unit(Sub(origin, start)), speed * factor);
    Name *names[3] = { &a, &b, &c };
    Params params(variant, kind, names, value, self->transform * Scale(scale));
    PieceEntity_create(&params, start, velocity);
}
