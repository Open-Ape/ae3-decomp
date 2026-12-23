/* matching device: use VU0 registers for matrix construction. */
#include "common.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 supplies the unit W lane. */
register Vec unit asm("vf0");

struct Name { u128 lo, hi; };
struct Matrix { u128 row[4]; Matrix(); };

extern "C" {
Matrix *func_0023CE90(void *);
s32 func_0023C168(void *, const Name *);
Matrix *func_00441F70(Matrix *, const Matrix *, const Matrix *);
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix m;
    func_00441F70(&m, &a, &b);
    return m;
}

static inline Matrix Scale(f32 scale)
{
    Matrix m;
    m.row[3] = (u128)unit;
    /* matching device: share vf1 across the three row masks. */
    register Vec v asm("vf1") = (Vec)m2c_ee_vec4_bits(scale, scale, scale, 0.0f);
    m.row[0] = (u128)__builtin_mips5900_vsub(14, v, v, v);
    m.row[1] = (u128)__builtin_mips5900_vsub(13, v, v, v);
    m.row[2] = (u128)__builtin_mips5900_vsub(11, v, v, v);
    return Matrix(m);
}

static inline Vec LengthSquared(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    return __builtin_mips5900_vaddbc(15, d, d, 4, d);
}

static inline Vec Normalize(Vec v)
{
    Vec d = LengthSquared(v);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    return __builtin_mips5900_vmulf(15, v, inv, v);
}

static inline u128 Position(Vec v)
{
    /* matching device: pack Z with 1.0f and retain both low lanes. */
    s128 hi = m2c_ee_ppacw_bits(1.0f, (s128)v);
    return m2c_ee_pcpyld(m2c_ee_prot3w(hi), (s128)v);
}

static inline Vec TransformPoint(const Matrix &m, Vec v)
{
    Vec r = __builtin_mips5900_vmulbc(15, (Vec)m.row[0], v, 1, v);
    r = __builtin_mips5900_vmaddbc(15, r, (Vec)m.row[1], v, 2, r);
    r = __builtin_mips5900_vmaddbc(15, r, (Vec)m.row[2], v, 4, r);
    return __builtin_mips5900_vmaddbc(15, r, (Vec)m.row[3], unit, 8, r);
}

static inline f32 Length(Vec v)
{
    f32 x;
    Vec sum = LengthSquared(v);
    /* matching device: extract the low word as a scalar before the square root. */
    asm("sll %0,%1,0" : "=r"(x) : "r"((s128)sum));
    return __builtin_sqrtf(x);
}

struct Skeleton { u8 pad[0x80]; Matrix world; };
struct Model { u8 pad[0xFC]; Skeleton *skeleton; };
struct Owner { Model *model; u8 pad[0x30]; };
struct Params { u8 pad[0x24]; s32 id; };
struct Part { u8 pad[4]; Params *params; };
struct Actor {
    u8 pad[0x2E4];
    Part *part;
    u8 pad2E8[0x3D8];
    Vec pos;
};
struct State {
    u8 pad[4];
    Owner *owner;
    u8 pad8[0x64];
    Actor *actor;
    u8 pad70[0x10];
    Owner first, second;
    u8 padE8[8];
    Matrix result;
    u8 active, pending, large, disabled;
};

extern "C" {
extern const char D_0070BDB0[];
Name Octaword_fromText(const char *) throw();
void func_00344644(Actor *, Owner *, s32);
void func_0033A9D8(Owner *);
void func_0033A980(Owner *, s32);
}

extern "C" void func_00329090(State *self)
{
    Actor *actor = self->actor;
    s32 id = actor->part->params->id;
    if (self->active) {
        func_00344644(actor, &self->second, 8);
        func_0033A9D8(&self->second);
        func_0033A980(&self->second, id);
        if (!self->pending || self->disabled)
            return;

        Skeleton *skel = self->second.model->skeleton;
        Matrix *base = func_0023CE90(skel);
        Name name = Octaword_fromText(D_0070BDB0);
        s32 index = func_0023C168(skel, &name);
        Matrix joint = base[index];
        f32 scale = self->large ? 3.0f : 2.0f;
        /* matching device: form scale and translation from packed scalar lanes. */
        Matrix result = joint * Scale(scale);
        base[index] = result;
        s128 offset = m2c_ee_vec4_bits(0, 0, -5, 1);
        Vec point = TransformPoint(joint, (Vec)offset);
        result.row[3] = (u128)point;
        Matrix transformed = skel->world * result;
        self->result.row[0] = transformed.row[0];
        self->result.row[1] = transformed.row[1];
        self->result.row[2] = transformed.row[2];
        Vec end = (Vec)transformed.row[3];
        self->result.row[3] = (u128)end;
        Vec pos = actor->pos;
        Vec delta = __builtin_mips5900_vsub(15, end, pos, pos);
        f32 length = Length(delta);
        /* matching device: recompute the length for the normalization step. */
        asm("" : "+j"(delta));
        if (length > 20.0f) {
            Vec dir = Normalize(delta);
            Vec step = __builtin_mips5900_vmulf(15, dir, 20.0f, dir);
            self->result.row[3] = Position(__builtin_mips5900_vadd(15, pos, step, step));
        }
        self->pending = 0;
    } else {
        func_00344644(actor, self->owner, 8);
        func_00344644(actor, &self->first, 7);
        func_0033A9D8(&self->first);
        func_0033A980(&self->first, id);
    }
}
