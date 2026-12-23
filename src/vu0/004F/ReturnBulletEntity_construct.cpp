/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector builtins. */
// ReturnBulletEntity_construct: constructor of a shot object. Looks the shot up by name, sets its start position and
// direction, creates its model unless the model name is empty, and starts its effects.
#include "game/entity/ReturnBulletEntity.h"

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
    NameArg(const Name &n) { *this = *(const NameArg *)&n; }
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

static inline bool modelIs(const ReturnBulletEntityParams *params, const Name &o)
{
    const Name &model = (const Name &)params->model;
    return Equal(model.a, o.a) && Equal(model.b, o.b);
}

extern "C" {
extern u64 D_006A2F28;
extern const u8 ReturnBulletEntity_vtable[];
extern const char D_006E9C50[], D_006E9DA0[], D_006E9DB0[];
void Entity_construct_base(ReturnBulletEntity *, const char *, s32, void *, s32);
void EntityHandle_constructOrEmpty(void *, void *);
void func_004432CC(void *);
s32 func_001D6914();
/* matching device: the definition returns the address as a plain word. */
void *func_00246F88(const char *, s32);
/* matching device: the definition takes the name by value and returns a plain word; the call passes the address of its own copy. */
ReturnBulletEntityParams *func_001D68D0(void *, const Name &);
void Octaword_fromText(void *, const char *);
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

inline Name::Name(const char *text) { Octaword_fromText(this, text); }
inline NameArg::NameArg(const char *text) { Octaword_fromText(this, text); }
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

static inline void Attach(Handle *handle, const ReturnBulletEntity *self)
{
    Matrix m;
    func_0015E104(&m, Q(Sub(Sub(vz, vz), self->direction)), (u128)self->location);
    func_0015DF6C(func_001652A8(handle), &m);
}

static inline void StartEffect(Handle *out, const ReturnBulletEntity *self, const Name &effect)
{
    func_00238C80(out, (u128 &)self->location, NameArg(effect), (u128 &)self->direction, self->params->scale);
}

/* matching device: (u128 &) reads or writes a vector as a quadword, which keeps the order of the loads and stores. */
extern "C" void ReturnBulletEntity_construct(ReturnBulletEntity *self, void *owner, const char *name, u128 position,
                                             u128 direction, void *source,
                              void *target)
{
    Entity_construct_base(self, D_006E9DA0, 0x390, owner, 7);
    *(const void **)self = ReturnBulletEntity_vtable;
    EntityHandle_constructOrEmpty(&self->source, source);
    EntityHandle_constructOrEmpty(&self->target, target);
    func_004432CC(&self->hits);
    self->link.shot = 0;
    self->link.params = 0;
    self->link.event = 0;
    self->link.target = 0;
    self->link.listener = 0;
    u64 serial = D_006A2F28++;
    self->body[0] = 0xFFFF;
    self->body[1] = 0xFFFF;
    self->trail[0] = 0xFFFF;
    self->trail[1] = 0xFFFF;
    self->serial = serial;
    void *table = func_00246F88(D_006E9DB0, func_001D6914());
    ReturnBulletEntityParams *params = func_001D68D0(table, Name(name));
    self->params = params;
    self->ownParams = 0;
    (u128 &)self->position = position;
    (u128 &)self->location = position;
    (u128 &)self->previous = position;
    (u128 &)self->direction = Q(Normalized(F(direction)));
    self->speed = params->speed;
    self->acceleration = params->acceleration;
    self->time = 0.0f;
    if (modelIs(params, Name())) {
        self->model = 0;
    } else {
        self->model = func_0027F8CC(findModelSet(), (const Name &)self->params->model,
                                    Translate(position) * func_00238DF8((u128)self->direction)
                                        * Scale(self->params->scale), 0);
    }
    /* matching device: the handle shares its storage with a word, which places it after the other locals. */
    union { s32 word; Handle handle; } out;
    StartEffect(&out.handle, self, (const Name &)self->params->startEffect);
    func_00238D48((u128)self->location, NameArg((const Name &)self->params->startSound));
    StartEffect(&out.handle, self, (const Name &)self->params->bodyEffect);
    *(Handle *)self->body = out.handle;
    if (func_001651E4((Handle *)self->body))
        Attach((Handle *)self->body, self);
    StartEffect(&out.handle, self, (const Name &)self->params->trailEffect);
    *(Handle *)self->trail = out.handle;
    StartEffect(&out.handle, self, (const Name &)self->params->tipEffect);
    *(Handle *)self->trail = out.handle;
    /* The second effect is tested, but the first one is attached again. */
    if (func_001651E4((Handle *)self->trail))
        Attach((Handle *)self->body, self);
    self->returned = false;
    self->active = true;
    self->following = true;
}
