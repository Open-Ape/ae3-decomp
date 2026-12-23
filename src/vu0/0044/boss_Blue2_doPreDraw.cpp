/* matching device: -mvu0-use-vf1-vf31 enables the vector arithmetic on VU0. */
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: read the constant VU0 vector (0, 0, 0, 1). */
register v4sf vz asm("vf0");

struct Matrix {
    u128 x, y, z, w;
    Matrix() {}
    Matrix(const Matrix &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
};

struct Name { s128 q[2]; };

struct Model {
    u8 pad[0x80];
    u128 scale;
    u8 gap90[0xF0];
    Matrix transform;
};

/* Inferred from the two models, the state tests and the effect calls. */
struct boss_Blue2 {
    struct Methods {
        u8 pad[0x2C];
        Matrix (*matrix)(boss_Blue2 *);
    } *vt;
    u8 pad4[0x54];
    s32 state;
    u8 gap5C[0x84];
    Model *model;
    u8 gapE4[12];
    u128 position, facing;
    u8 gap110[0x30];
    Model *other;
    u8 gap144[0x97C];
    u8 shake[4];
};

extern "C" {
extern const char D_006B9220[];
void func_00108710(u128, const Name *);
void func_0010E794(Model *);
void func_00246604(void *);
s32 func_0026CC60();
void func_00276234(Model *, u128 *);
void func_00276538(Model *, u128);
void func_0028572C(s32, u128, Matrix, u128, boss_Blue2 *, s32);
Name Octaword_fromText(const char *);
void func_00441F40(Matrix *);
}

/* matching device: pack the scalar lanes without a memory round trip. */
static inline u128 Pack(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw(zw, xy);
}

static inline Matrix Identity()
{
    Matrix m;
    func_00441F40(&m);
    v2di zero = (v2di)(__int128_t)0;
    u128 w = (u128)__builtin_mips5900_pcpyud(zero, (v2di)__builtin_mips5900_prot3w((v4si)vz));
    u128 y = (u128)__builtin_mips5900_pcpyud((v2di)w, zero);
    u128 x = (u128)__builtin_mips5900_prot3w((v4si)y);
    u128 z = (u128)__builtin_mips5900_prot3w((v4si)x);
    m.w = w;
    m.x = x;
    m.y = y;
    m.z = z;
    return Matrix(m);
}

static inline void Place(Model *o, Matrix m, u128 *position)
{
    o->transform = m;
    func_00276234(o, position);
}

static inline u128 Add(u128 a, u128 b) { return (u128)__builtin_mips5900_vadd(15, (v4sf)a, (v4sf)b, (v4sf)a); }
static inline u128 Sub(u128 a, u128 b) { return (u128)__builtin_mips5900_vsub(15, (v4sf)a, (v4sf)b, (v4sf)a); }
static inline u128 Scale(u128 v, f32 f) { return (u128)__builtin_mips5900_vmulf(15, (v4sf)v, f, (v4sf)v); }

static inline void Effect(u128 at)
{
    Name name = Octaword_fromText(D_006B9220);
    func_00108710(at, &name);
}

extern "C" void boss_Blue2_doPreDraw(boss_Blue2 *p)
{
    func_00276538(p->model, p->facing);
    func_00276538(p->other, p->facing);
    u128 scale = Pack(1.8f, 1.8f, 1.8f, 0.0f);
    Matrix m = p->vt->matrix(p);
    if (p->state == 1)
        m = Identity();
    Place(p->other, m, &p->position);
    p->other->scale = scale;
    func_0010E794(p->other);
    Place(p->model, m, &p->position);
    if (p->state != 1) {
        p->model->scale = scale;
        func_0010E794(p->model);
    }
    if (p->state != 4)
        Effect(Add(p->position, Pack(0.0f, 15.0f, 10.0f, 0.0f)));
    else
        Effect(Add(p->position, Pack(0.0f, 10.0f, 0.0f, 0.0f)));
    func_0010E794(p->other);
    if (p->state == 4 && !func_0026CC60()) {
        u128 size = Pack(20.0f, 20.0f, 20.0f, 0.0f);
        func_0028572C(8, Sub(p->position, Scale(p->facing, 10.0f)), Identity(), size, p, 0);
    }
    func_00246604(p->shake);
}
