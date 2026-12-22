/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector builtins. */
// func_004F5444: constructor of a shot object. Looks the shot up by name, sets its start position and direction,
// creates its model unless the model name is empty, and starts its effects. Field names are inferred from their use.
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: vf0 is the constant vector (0, 0, 0, 1). */
register v4sf vz asm("vf0");

static inline u128 Q(v4sf a) { return (u128)a; }
static inline u128 Q(v4si a) { return (u128)a; }
static inline v4sf F(u128 a) { return (v4sf)a; }

static inline v4sf Sub(v4sf a, v4sf b) { return __builtin_mips5900_vsub(15, a, b, a); }
static inline v4sf Normalized(v4sf v)
{
    v4sf d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vz, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, v, inv, d);
    return d;
}

static inline s32 Equal(const v4si &a, const v4si &b)
{
    v4si eq = __builtin_mips5900_pceqw((v4si)a, (v4si)b);
    s32 result;
    /* matching device: reduce the four lane comparisons to one flag. */
    asm("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(result) : "r"(eq));
    return result;
}

struct Name {
    v4si a, b;
    Name() { v4si zero = (v4si)(__int128_t)0; a = zero; b = zero; }
    Name(const char *text);
    bool operator==(const Name &n) const { return Equal(a, n.a) && Equal(b, n.b); }
};

/* matching device: same layout as Name, as a separate byte type: it gets its own stack slot and its copies keep the
   order of the reads around them. */
struct __attribute__((aligned(16))) NameArg {
    char c[32];
    NameArg(const char *text);
    NameArg(const Name &n) { *this = (const NameArg &)n; }
};

struct Handle {
    u16 index, generation;
};

struct Matrix {
    u128 r[4];
    Matrix();
};
struct Rows {
    v4si x, y, z;
    v4sf w;
    Rows() {}
    Rows(const Rows &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
};

struct Params {
    u8 pad00[0x80];
    Name flash;
    u8 padA0[0x40];
    Name trail, body, trailTip;
    u8 pad140[0x20];
    Name model;
    u8 pad180[0x20];
    Name sound;
    u8 pad1C0[0x40];
    f32 acceleration;
    u8 pad204[0x18];
    f32 scale;
    u8 pad220[0x18];
    f32 speed;
    bool modelIs(const Name &o) const { return Equal(model.a, o.a) && Equal(model.b, o.b); }
};
struct Object {
    const void *methods;
    u8 pad04[0x2C];
    u128 center;
    u8 pad40[0x18];
    bool hidden;
    u8 pad59[0x17];
    u128 position, previous, direction;
    f32 speed, acceleration, time;
    bool tracking, active;
    u8 padAE[2];
    u8 source[8], target[8];
    u8 data[0x290];
    Params *params;
    s32 field354, field358, field35C, field360, field364, field368;
    u8 pad36C[4];
    u64 serial;
    void *model;
    Handle bodyEffect, trailEffect;
};

extern "C" {
extern u64 D_006A2F28;
extern const u8 D_006AE918[];
extern const char D_006E9C50[], D_006E9DA0[], D_006E9DB0[];
void func_0020AE70(Object *, const char *, s32, void *, s32);
void func_0020B2FC(void *, void *);
void func_004432CC(void *);
s32 func_001D6914();
/* matching device: the definition returns the address as a plain word. */
void *func_00246F88(const char *, s32);
/* matching device: the definition takes the name by value and returns a plain word; the call passes the address of its own copy. */
Params *func_001D68D0(void *, const Name &);
void func_0035AB88(void *, const char *);
Handle *func_00238C80(Handle *, u128, const NameArg &, u128, f32);
s32 func_00238D48(u128, const NameArg &);
/* matching device: returned by value here; the definition takes the result address as its first argument. */
Matrix func_00238DF8(u128);
s128 func_0044BD3C(f32, f32, f32, f32);
void func_00441F40(void *);
v4sf *func_00441F70(Matrix *, const Matrix *, const Matrix *);
Matrix *func_004585E0(Matrix *, u128);
void *func_00281870();
/* matching device: the definition returns the address as a plain word. */
void *func_0028197C(void *, const NameArg &);
void *func_0027F8CC(void *, const Name &, const Matrix &, s32);
s32 func_001651E4(Handle *);
void *func_001652A8(Handle *);
void func_0015DF6C(void *, const Matrix *);
void func_0015E104(Matrix *, u128, u128);
}

inline Name::Name(const char *text) { func_0035AB88(this, text); }
inline NameArg::NameArg(const char *text) { func_0035AB88(this, text); }
inline Matrix::Matrix() { func_00441F40(this); }

static inline Rows Translate(u128 t)
{
    Rows m;
    func_00441F40(&m);
    v4sf w;
    w = __builtin_mips5900_vmove(7, F(t), w);
    w = __builtin_mips5900_vmove(8, vz, w);
    v2di z = (v2di)(__int128_t)0;
    v2di r3 = __builtin_mips5900_pcpyud(z, (v2di)__builtin_mips5900_prot3w((v4si)vz));
    v2di r1 = __builtin_mips5900_pcpyud(r3, z);
    v4si r0 = __builtin_mips5900_prot3w((v4si)r1);
    v4si r2 = __builtin_mips5900_prot3w(r0);
    m.w = w;
    m.x = r0;
    m.y = (v4si)r1;
    m.z = r2;
    return Rows(m);
}
static inline Matrix operator*(const Rows &a, const Matrix &b)
{
    Matrix r;
    func_00441F70(&r, (const Matrix *)&a, &b);
    return r;
}
static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix r;
    func_00441F70(&r, &a, &b);
    return r;
}
static inline Matrix Scale(f32 s)
{
    Matrix m;
    return Matrix(*func_004585E0(&m, (u128)func_0044BD3C(s, s, s, 0)));
}

static inline void *findModelSet() { void *owner = func_00281870(); return func_0028197C(owner, NameArg(D_006E9C50)); }

static inline void Attach(Handle *handle, const Object *self)
{
    Matrix m;
    func_0015E104(&m, Q(Sub(Sub(vz, vz), F(self->direction))), self->position);
    func_0015DF6C(func_001652A8(handle), &m);
}

static inline void StartEffect(Handle *out, const Object *self, const Name &effect)
{
    func_00238C80(out, self->position, NameArg(effect), self->direction, self->params->scale);
}

extern "C" void func_004F5444(Object *self, void *owner, const char *name, u128 position, u128 direction, void *source,
                              void *target)
{
    func_0020AE70(self, D_006E9DA0, 0x390, owner, 7);
    self->methods = D_006AE918;
    func_0020B2FC(self->source, source);
    func_0020B2FC(self->target, target);
    func_004432CC(self->data);
    self->field358 = 0;
    self->field35C = 0;
    self->field360 = 0;
    self->field364 = 0;
    self->field368 = 0;
    u64 serial = D_006A2F28++;
    self->bodyEffect.index = 0xFFFF;
    self->bodyEffect.generation = 0xFFFF;
    self->trailEffect.index = 0xFFFF;
    self->trailEffect.generation = 0xFFFF;
    self->serial = serial;
    void *table = func_00246F88(D_006E9DB0, func_001D6914());
    Params *params = func_001D68D0(table, Name(name));
    self->params = params;
    self->field354 = 0;
    self->center = position;
    self->position = position;
    self->previous = position;
    self->direction = Q(Normalized(F(direction)));
    self->speed = params->speed;
    self->acceleration = params->acceleration;
    self->time = 0.0f;
    if (params->modelIs(Name())) {
        self->model = 0;
    } else {
        self->model = func_0027F8CC(findModelSet(), self->params->model,
                                    Translate(position) * func_00238DF8(self->direction) * Scale(self->params->scale), 0);
    }
    /* matching device: the handle shares its storage with a word, which places it after the other locals. */
    union { s32 word; Handle handle; } out;
    StartEffect(&out.handle, self, self->params->flash);
    func_00238D48(self->position, NameArg(self->params->sound));
    StartEffect(&out.handle, self, self->params->body);
    self->bodyEffect = out.handle;
    if (func_001651E4(&self->bodyEffect))
        Attach(&self->bodyEffect, self);
    StartEffect(&out.handle, self, self->params->trail);
    self->trailEffect = out.handle;
    StartEffect(&out.handle, self, self->params->trailTip);
    self->trailEffect = out.handle;
    /* The second effect is tested, but the first one is attached again. */
    if (func_001651E4(&self->trailEffect))
        Attach(&self->bodyEffect, self);
    self->hidden = false;
    self->active = true;
    self->tracking = true;
}
