#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector operations. */
typedef float Vec __attribute__((vector_size(16)));

/* matching device: vf0 supplies the constant 0, 0, 0, 1 row. */
register Vec unit asm("vf0");

/* Four rows; the last one holds the position. */
struct Matrix {
    s128 r[4];
    Matrix() {}
    Matrix(const Matrix &m) { r[0] = m.r[0]; r[1] = m.r[1]; r[2] = m.r[2]; r[3] = m.r[3]; }
    Matrix &operator=(const Matrix &m)
    {
        r[0] = m.r[0]; r[1] = m.r[1]; r[2] = m.r[2]; r[3] = m.r[3];
        return *this;
    }
};

extern "C" void Matrix_construct(Matrix *);

/* Layouts inferred from the accesses below. */
namespace {

struct Node {
    struct Table {
        u8 pad[0xC];
        s32 (*locate)(Node *, s128, Matrix *);
    } *vtable;
    u8 pad4[0x2C];
    s128 position;
};
struct Body {
    u8 pad[0x20];
    s128 position;
    u8 pad30[0x2C];
    f32 height;
};
struct Action {
    u8 pad[0x6C];
    Body *body;
    u8 pad70[8];
    Node *target;
    u8 pad7C[12];
    u32 kind;
};

static inline s128 setY(s128 v, f32 y)
{
    s128 lo;
    /* matching device: replace the Y word without converting the float. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), lo);
}

static inline s128 setW(s128 v, f32 w)
{
    s128 hi;
    /* matching device: pack Z beside the new W without converting the float. */
    asm("ppacw %0,%1,%2" : "=r"(hi) : "r"(w), "r"(v));
    return m2c_ee_pcpyld(m2c_ee_prot3w(hi), v);
}

static inline f32 getX(Vec v)
{
    f32 x;
    /* matching device: extract the low word as float bits. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

static inline f32 length(Vec v)
{
    v = __builtin_mips5900_vmul(15, v, v, v);
    v = __builtin_mips5900_vaddbc(11, v, v, 2, v);
    v = __builtin_mips5900_vaddbc(15, v, v, 4, v);
    return __builtin_sqrtf(getX(v));
}

static inline Matrix translate(s128 t)
{
    Matrix m;
    Matrix_construct(&m);
    /* the two masked moves below define all four lanes */
    Vec w;
    w = __builtin_mips5900_vmove(7, (Vec)t, w);
    w = __builtin_mips5900_vmove(8, unit, w);
    s128 r3 = m2c_ee_pcpyud(0, m2c_ee_prot3w((s128)unit));
    s128 r1 = m2c_ee_pcpyud(r3, 0);
    s128 r0 = m2c_ee_prot3w(r1);
    s128 r2 = m2c_ee_prot3w(r0);
    m.r[3] = (s128)w;
    m.r[0] = r0;
    m.r[1] = r1;
    m.r[2] = r2;
    return Matrix(m);
}

}

extern "C" {
extern const s128 D_00712890;
Node *AimTarget_getEntity(Action *);
s32 player_getCostume();

/* Builds the monkey's hold matrix from an attachment or the monkey itself, applying a downward offset for capture
 * variants zero and one. */
void CatchTarget_Monkey_getMatrix(Action *self, Matrix *out)
{
    s128 offset = 0;
    Node *target = self->target;
    if (target) {
        *out = translate(target->position);
        if (self->kind < 2)
            offset = m2c_ee_vec4_bits(0, -3.5f, 0, 0);
    } else {
        Node *node = AimTarget_getEntity(self);
        if (node && !(u8)node->vtable->locate(node, D_00712890, out))
            *out = translate(node->position);
    }
    if (player_getCostume() == 5 && length((Vec)out->r[3]) > 100000.0f) {
        Body *body = self->body;
        out->r[3] = setY(body->position, body->height);
    }
    Vec p = __builtin_mips5900_vadd(15, (Vec)out->r[3], (Vec)offset, (Vec)out->r[3]);
    out->r[3] = setW((s128)p, 1.0f);
}
}
