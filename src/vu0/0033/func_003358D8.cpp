/* matching device: use VU0 registers for matrix construction. */
#include "common.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 supplies the unit W lane. */
register Vec unit asm("vf0");

typedef int Words __attribute__((vector_size(16)));
/* matching device: copy a name as two packed integer registers, lower half first. */
struct Name { Words v[2]; Name(const Name &o) { v[0] = o.v[0]; v[1] = o.v[1]; } };
struct Matrix { u128 row[4]; Matrix(); };

extern "C" {
/* matching device: address results and arguments are declared as pointers here. */
Matrix *func_0023CE90(void *);
s32 func_0023C168(void *, const Name *);
Matrix *func_00441F70(Matrix *, const Matrix *, const Matrix *);
}

static inline void operator*=(Matrix &a, const Matrix &b)
{
    Matrix m;
    func_00441F70(&m, &a, &b);
    a = m;
}

extern "C" {
s128 func_0044BD3C(f32, f32, f32, f32);
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
}

static inline Matrix RotateY(f32 angle)
{
    Matrix m;
    f32 s = func_0036DA14(angle);
    f32 c = func_0036DBF4(angle);
    /* matching device: pack the first row before the three out-of-line calls. */
    s128 x = m2c_ee_vec4_bits(c, 0.0f, -s, 0.0f);
    s128 y = func_0044BD3C(0.0f, 1.0f, 0.0f, 0.0f);
    s128 z = func_0044BD3C(s, 0.0f, c, 0.0f);
    s128 w = func_0044BD3C(0.0f, 0.0f, 0.0f, 1.0f);
    m.row[0] = x;
    m.row[1] = y;
    m.row[2] = z;
    m.row[3] = w;
    return Matrix(m);
}

/* The owner leads to the skeleton, and the actor has a world matrix at 0x690. */
struct Model { u8 pad[0xFC]; void *skeleton; };
struct Owner { Model *model; };
struct Actor { u8 pad[0x690]; Matrix world; };
extern "C" {
void func_00344644(Actor *, Owner *, s32);
Matrix *func_0023CDB4(void *);
void func_0023CF80(void *);
}

static inline Matrix Translate(s128 offset)
{
    Matrix m;
    /* matching device: reserve a destination for the masked XYZ and W writes. */
    Vec initial;
    /* matching device: neither instruction needs an incoming lane. */
    asm("" : "=j"(initial));
    Vec w = __builtin_mips5900_vmove(7, (Vec)offset, initial);
    w = __builtin_mips5900_vmove(8, unit, w);
    s128 y = m2c_ee_pcpyud(m2c_ee_pcpyud(0, m2c_ee_prot3w((s128)unit)), 0);
    s128 x = m2c_ee_prot3w(y);
    s128 z = m2c_ee_prot3w(x);
    m.row[3] = (u128)w;
    m.row[1] = y;
    m.row[0] = x;
    m.row[2] = z;
    return Matrix(m);
}

static inline Matrix Scale(f32 scale)
{
    Matrix m;
    Vec v = (Vec)func_0044BD3C(scale, scale, scale, 0.0f);
    m.row[0] = (u128)__builtin_mips5900_vsub(14, v, v, v);
    m.row[1] = (u128)__builtin_mips5900_vsub(13, v, v, v);
    m.row[2] = (u128)__builtin_mips5900_vsub(11, v, v, v);
    m.row[3] = (u128)unit;
    return Matrix(m);
}

static inline Vec TransformPoint(const Matrix &m, Vec v)
{
    Vec r = __builtin_mips5900_vmulbc(15, (Vec)m.row[0], v, 1, v);
    r = __builtin_mips5900_vmaddbc(15, r, (Vec)m.row[1], v, 2, r);
    r = __builtin_mips5900_vmaddbc(15, r, (Vec)m.row[2], v, 4, r);
    return __builtin_mips5900_vmaddbc(15, r, (Vec)m.row[3], unit, 8, r);
}

static inline Vec Transform(const Matrix &m, Vec v)
{
    Vec r = __builtin_mips5900_vmulbc(15, (Vec)m.row[0], v, 1, v);
    r = __builtin_mips5900_vmaddbc(15, r, (Vec)m.row[1], v, 2, r);
    r = __builtin_mips5900_vmaddbc(15, r, (Vec)m.row[2], v, 4, r);
    return __builtin_mips5900_vmaddbc(15, r, (Vec)m.row[3], v, 8, r);
}

struct Point { u128 pos; f32 radius; };
struct State {
    u8 pad[4];
    Owner *owner;
    u8 pad8[0x64];
    Actor *actor;
    u8 pad70[0x50];
    Point *first, *second;
    u8 padC8[8];
    u128 previousA, previousB;
    u8 padF0[8];
    f32 angle[2];
    u8 pad100[0x14];
    f32 scale;
    u8 pad118[8];
    Matrix transform;
    u128 right, left, center, offset;
};

extern "C" {
extern const Name D_0070EA70, D_0070EA90, D_0070EAB0, D_0070EAD0;
}

static inline Vec Add(Vec a, Vec b)
{
    return __builtin_mips5900_vadd(15, a, b, a);
}

/* matching device: positions are passed and returned in integer registers. */
static inline s128 PointBits(const Matrix &m, s128 v)
{
    Vec r = TransformPoint(m, (Vec)v);
    return (s128)r;
}

static inline s128 VectorBits(const Matrix &m, s128 v)
{
    Vec r = Transform(m, (Vec)v);
    return (s128)r;
}

extern "C" void func_003358D8(State *self)
{
    void *skel = self->owner->model->skeleton;
    /* The actor is read before the names are copied. */
    Actor *actor = self->actor;
    Name first = D_0070EA70;
    Name second = D_0070EA90;
    Name names[] = {D_0070EAB0, D_0070EAD0};
    func_00344644(actor, self->owner, 8);
    Matrix world = self->actor->world;
    Matrix *local = func_0023CDB4(skel);
    Matrix *joints = func_0023CE90(skel);
    for (s32 i = 0; i < 2; ++i) {
        s32 index = func_0023C168(skel, &names[i]);
        Matrix m = RotateY(self->angle[i]);
        if (i == 1)
            m *= Scale(self->scale);
        Matrix *joint = (Matrix *)((u32)local + ((u32)index << 6));
        m.row[3] = joint->row[3];
        *joint = m;
    }
    func_0023CF80(skel);

    s32 index = func_0023C168(skel, &first);
    Vec p = (Vec)((Matrix *)((u32)joints + ((u32)index << 6)))->row[3];
    s128 position = PointBits(world, (s128)p);
    self->transform = Translate(position);
    Vec toRight = (Vec)m2c_ee_vec4_bits(0, 0, 3, 0);
    Vec toLeft = (Vec)m2c_ee_vec4_bits(0, 0, -3, 0);
    Vec down = (Vec)m2c_ee_vec4_bits(0, -1, 0, 0);
    /* matching device: read the row as an integer so the first store is dropped. */
    u128 base = self->transform.row[3];
    Vec moved = Add((Vec)base, down);
    self->transform.row[3] = (u128)moved;
    Vec right = Add(p, toRight);
    self->right = (u128)PointBits(world, (s128)right);
    Vec left = Add(p, toLeft);
    self->left = (u128)PointBits(world, (s128)left);
    index = func_0023C168(skel, &second);
    Point *a = self->first;
    Point *b = self->second;
    a->radius = 4.0f;
    b->radius = 4.0f;
    Vec q = (Vec)((Matrix *)((u32)joints + ((u32)index << 6)))->row[3];
    s128 near = VectorBits(world, (s128)q);
    self->center = (u128)near;
    s128 ahead = m2c_ee_vec4_bits(0, 0, 10, 1);
    s128 far = VectorBits(world, ahead);
    self->offset = (u128)far;
    u128 last = self->left;
    a->pos = last;
    b->pos = world.row[3];
    self->previousA = self->left;
    self->previousB = self->right;
}
