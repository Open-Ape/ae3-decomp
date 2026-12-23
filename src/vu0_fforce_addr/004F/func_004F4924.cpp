/*
 * Constructor of a shot object. It looks the shot up by name in the shot table, copies its names and tuning values,
 * starts the spark effect and creates the shot's model at the start position.
 */
/* matching device: -fforce-addr keeps retail order of address loads. */
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

register v4sf vz asm("vf0");

/* matching device: names are held as quadwords but compared, cleared and passed as vectors */
#define VEC(x) (*(v4si *)&(x))

struct Name {
    s128 a, b;
    Name()
    {
        v4si zero = (v4si)(__int128_t)0;
        VEC(a) = zero;
        VEC(b) = zero;
    }
    Name(const char *text);
};

/* matching device: same layout as Name, as a separate type so that it gets its own stack slot */
struct NameArg {
    s128 a, b;
    NameArg(const Name &n)
    {
        VEC(a) = VEC(n.a);
        VEC(b) = VEC(n.b);
    }
};

/* matching device: same layout as Name, as a separate type so that it gets its own stack slot */
struct SetName {
    s128 a, b;
    SetName(const char *text);
};

/* matching device: the name copies are plain word copies */
struct NameWords {
    s32 w[8];
} __attribute__((aligned(16)));

struct Rows {
    s128 x, y, z;
    v4sf w;
    Rows() {}
    Rows(const Rows &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
};

struct Quads {
    u128 r[4];
};

struct Matrix {
    u128 r[4];
    Matrix();
};

/* The nontrivial copy returns it through a hidden pointer, the first parameter in the definition of func_00165578. */
struct Effect {
    s16 index, id;
    Effect() {}
    Effect(const Effect &h) : index(h.index), id(h.id) {}
} __attribute__((packed, aligned(2)));

static inline s32 equal(s128 a, s128 b)
{
    s128 eq = (s128)__builtin_mips5900_pceqw((v4si)a, (v4si)b);
    s32 result;
    asm("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(result) : "r"(eq));
    return result;
}

/* One entry of the shot table. */
struct Shot {
    u8 pad0[0x20];
    Name flash, spark, model;
    f32 f80, f84, f88, f8C, f90, f94;

    bool sparkIs(const Name &o) const
    {
        return equal((s128)VEC(spark.a), (s128)VEC(o.a)) && equal((s128)VEC(spark.b), (s128)VEC(o.b));
    }
};

static inline bool modelIs(const Shot *shot, const Name &o)
{
    return equal((s128)VEC(shot->model.a), (s128)VEC(o.a)) && equal((s128)VEC(shot->model.b), (s128)VEC(o.b));
}

struct ShotObject {
    void **methods;
    u8 pad4[0x2C];
    u128 position;
    u8 pad40[0x18];
    f32 field58;
    f32 field5C, field60, field64, field68, field6C;
    f32 field70, scale, field78, field7C;
    bool field80;
    u8 pad81[15];
    u128 origin;
    s32 owner;
    s64 serial;
    Name flash, spark;
    s32 fieldF0, fieldF4, fieldF8, fieldFC, field100, field104;
    s32 model;
    Effect effect;
};

extern "C" {
extern s64 D_006A2F28;
extern void *D_006AE9D8[];
extern const char D_006E9C50[], D_006E9CE8[], D_006E9CF8[];
void func_0020AE70(ShotObject *, const char *, s32, s32, s32);
s32 func_001D7430();
s32 func_00246F88(const char *, s32);
Shot *func_001D73EC(s32, const Name &);
void func_0035AB88(void *, const char *);
Effect func_00165578(const NameArg &, u128);
void func_00441F40(void *);
void func_00441F70(void *, const void *, const void *);
u128 func_0044BD3C(f32, f32, f32, f32);
Quads *func_004585E0(void *, u128);
void *func_00281870();
void *func_0028197C(void *, const SetName &);
s32 func_0027F8CC(void *, const Name &, const Matrix &, s32);
void func_004F4924(ShotObject *, s32, const char *, u128, s32);
}

inline Name::Name(const char *text) { func_0035AB88(this, text); }
inline SetName::SetName(const char *text) { func_0035AB88(this, text); }

static inline Rows Translate(u128 t)
{
    Rows m;
    func_00441F40(&m);
    v4sf w;
    w = __builtin_mips5900_vmove(7, (v4sf)t, w);
    w = __builtin_mips5900_vmove(8, vz, w);
    v2di z = (v2di)(__int128_t)0;
    v2di r3 = __builtin_mips5900_pcpyud(z, (v2di)__builtin_mips5900_prot3w((v4si)vz));
    v2di r1 = __builtin_mips5900_pcpyud(r3, z);
    v4si r0 = __builtin_mips5900_prot3w((v4si)r1);
    v4si r2 = __builtin_mips5900_prot3w(r0);
    m.w = w;
    m.x = (s128)r0;
    m.y = (s128)r1;
    m.z = (s128)r2;
    return Rows(m);
}

inline Matrix::Matrix() { func_00441F40(this); }

static inline Quads Scale(f32 x, f32 y, f32 z)
{
    u128 v = func_0044BD3C(x, y, z, 0.0f);
    Matrix m;
    return *func_004585E0(&m, v);
}

static inline Matrix operator*(const Rows &a, const Quads &b)
{
    Matrix r;
    func_00441F70(&r, &a, &b);
    return r;
}

static inline void *findModelSet()
{
    return func_0028197C(func_00281870(), SetName(D_006E9C50));
}

void func_004F4924(ShotObject *self, s32 id, const char *name, u128 position, s32 owner)
{
    Effect unused; /* matching device: takes the first stack slot */
    func_0020AE70(self, D_006E9CE8, 0x110, id, 7);
    self->methods = D_006AE9D8;
    self->fieldF0 = 0;
    self->fieldF4 = 0;
    self->fieldF8 = 0;
    self->fieldFC = 0;
    self->field100 = 0;
    self->field104 = 0;
    s64 serial = D_006A2F28++;
    self->owner = owner;
    self->effect.index = -1;
    self->effect.id = -1;
    self->serial = serial;

    s32 table = func_00246F88(D_006E9CF8, func_001D7430());
    Shot *shot = func_001D73EC(table, Name(name));
    self->field58 = 0;
    (NameWords &)self->flash = (const NameWords &)shot->flash;
    (NameWords &)self->spark = (const NameWords &)shot->spark;
    self->field5C = shot->f8C;
    self->field60 = shot->f94;
    self->field64 = shot->f88;
    self->field68 = shot->f90;
    self->field6C = shot->f84;
    self->field7C = shot->f80;
    self->origin = position;
    self->position = position;
    self->field80 = true;
    self->model = 0;
    self->field70 = 0;
    self->scale = 0;
    self->field78 = 0;

    if (!shot->sparkIs(Name()))
        self->effect = func_00165578(shot->spark, position);
    /* matching device: the model name is taken before the test, and compared through the shot pointer. */
    const Name &model = shot->model;
    if (!modelIs(shot, Name())) {
        self->model = func_0027F8CC(findModelSet(), model,
                                    Translate(self->origin) * Scale(self->scale, 0.0f, self->scale), 0);
    }
}
