/*
 * Constructor of a shot object. It looks the shot up by name in the shot table, copies its names and tuning values,
 * starts the spark effect and creates the shot's model at the start position.
 */
/* matching device: -fforce-addr keeps retail order of address loads. */
#include "game/entity/ShockWaveEntity.h"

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

static inline bool effectIs(const ShockWaveEntityParams *shot, const Name &o)
{
    return equal((s128)VEC(shot->effect.lo), (s128)VEC(o.a)) && equal((s128)VEC(shot->effect.hi), (s128)VEC(o.b));
}

static inline bool modelIs(const ShockWaveEntityParams *shot, const Name &o)
{
    return equal((s128)VEC(shot->model.lo), (s128)VEC(o.a)) && equal((s128)VEC(shot->model.hi), (s128)VEC(o.b));
}

extern "C" {
extern s64 D_006A2F28;
extern void *ShockWaveEntity_vtable[];
extern const char D_006E9C50[], D_006E9CE8[], D_006E9CF8[];
void Entity_construct_base(ShockWaveEntity *, const char *, s32, s32, s32);
s32 func_001D7430();
s32 func_00246F88(const char *, s32);
ShockWaveEntityParams *func_001D73EC(s32, const Name &);
void Octaword_fromText(void *, const char *);
Effect func_00165578(const NameArg &, u128);
void func_00441F40(void *);
void func_00441F70(void *, const void *, const void *);
u128 func_0044BD3C(f32, f32, f32, f32);
Quads *func_004585E0(void *, u128);
void *func_00281870();
void *func_0028197C(void *, const SetName &);
s32 func_0027F8CC(void *, const Name &, const Matrix &, s32);
void ShockWaveEntity_construct(ShockWaveEntity *, s32, const char *, u128, s32);
}

inline Name::Name(const char *text) { Octaword_fromText(this, text); }
inline SetName::SetName(const char *text) { Octaword_fromText(this, text); }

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

/* matching device: (u128 &) reads or writes a vector as a quadword, which keeps the order of the loads and stores. */
void ShockWaveEntity_construct(ShockWaveEntity *self, s32 id, const char *name, u128 position, s32 owner)
{
    Effect unused; /* matching device: takes the first stack slot */
    Entity_construct_base(self, D_006E9CE8, 0x110, id, 7);
    *(void ***)self = ShockWaveEntity_vtable;
    self->inner.first = 0;
    self->inner.last = 0;
    self->inner.end = 0;
    self->outer.first = 0;
    self->outer.last = 0;
    self->outer.end = 0;
    s64 serial = D_006A2F28++;
    self->source = (Entity *)owner;
    ((Effect *)self->effect)->index = -1;
    ((Effect *)self->effect)->id = -1;
    self->serial = serial;

    s32 table = func_00246F88(D_006E9CF8, func_001D7430());
    ShockWaveEntityParams *shot = func_001D73EC(table, Name(name));
    self->time = 0;
    (NameWords &)self->hitKind = (const NameWords &)shot->hitKind;
    (NameWords &)self->effectName = (const NameWords &)shot->effect;
    self->duration = shot->duration;
    self->startRadius = shot->startRadius;
    self->endRadius = shot->endRadius;
    self->startRatio = shot->startRatio;
    self->endRatio = shot->endRatio;
    self->power = shot->power;
    (u128 &)self->location = position;
    (u128 &)self->position = position;
    self->f80 = true;
    self->model = (void *)0;
    self->innerRadius = 0;
    self->outerRadius = 0;
    self->ratio = 0;

    if (!effectIs(shot, Name()))
        *(Effect *)self->effect = func_00165578((const Name &)shot->effect, position);
    /* matching device: the model name is taken before the test, and compared through the shot pointer. */
    const Name &model = (const Name &)shot->model;
    if (!modelIs(shot, Name())) {
        self->model = (void *)func_0027F8CC(findModelSet(), model,
                                    Translate((u128)self->location) * Scale(self->outerRadius, 0.0f, self->outerRadius), 0);
    }
}
