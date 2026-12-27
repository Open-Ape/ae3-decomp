/* matching device: -mvu0-use-vf1-vf31 for the vector arithmetic. */
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 supplies the constant lanes. */
register Vec unit asm("vf0");

/* Layouts inferred from the row copies and the two node lookups. */
struct Matrix {
    s128 x, y, z;
    s128 w;
    Matrix() {}
    Matrix(const Matrix &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
};
struct Transform { Vec row[4]; };
struct Copy { s128 row[4]; };
struct Node {
    struct Methods {
        void (*place)(Node *, const Matrix *, s32);
        void *unk4;
        Node *(*find)(Node *, s128);
        s32 (*locate)(Node *, s128, Matrix *);
    } *vt;
};
struct Owner {
    u8 pad[0x680];
    u8 track[0x740 - 0x680];
    Copy pose;
};
struct State {
    void *vt;
    Owner *owner;
    bool active;
};

extern "C" {
extern const s128 D_006D5C70, D_006D5C30;
extern const Vec D_00735460;
void Matrix_construct(void *);
Node *EntityHandle_get(void *);
}

static inline Matrix Translate(s128 t)
{
    Matrix m;
    Matrix_construct(&m);
    Vec w;
    w = __builtin_mips5900_vmove(7, (Vec)t, w);
    w = __builtin_mips5900_vmove(8, unit, w);
    s128 zero = 0;
    s128 r3 = m2c_ee_pcpyud(zero, m2c_ee_prot3w((s128)unit));
    s128 r1 = m2c_ee_pcpyud(r3, zero);
    s128 r0 = m2c_ee_prot3w(r1);
    s128 r2 = m2c_ee_prot3w(r0);
    m.w = (s128)w;
    m.x = r0;
    m.y = r1;
    m.z = r2;
    return Matrix(m);
}

static inline s128 Point(s128 v)
{
    return m2c_ee_pcpyld(m2c_ee_prot3w(m2c_ee_ppacw_bits(1.0f, v)), v);
}

static inline Vec Apply(const Transform &m, Vec v)
{
    Vec t, o;
    t = __builtin_mips5900_vmulbc(15, m.row[0], v, 1, t);
    t = __builtin_mips5900_vmaddbc(15, t, m.row[1], v, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, m.row[2], v, 4, t);
    o = __builtin_mips5900_vmaddbc(15, t, m.row[3], v, 8, o);
    return o;
}

/* While active, moves the "force" node by the offset from the waist to the aim point. */
extern "C" s32 ElephantThrow_interactBusy(State *self)
{
    if (self->active) {
        Copy pose = self->owner->pose;
        Matrix waist;
        Matrix_construct(&waist);
        Node *node = EntityHandle_get(self->owner->track);
        node->vt->locate(node, D_006D5C70, &waist);
        Vec p = Apply((const Transform &)pose, D_00735460);
        s128 target = Point((s128)__builtin_mips5900_vsub(15, p, (Vec)waist.w, p));
        node = EntityHandle_get(self->owner->track);
        Node *force = node->vt->find(node, D_006D5C30);
        Matrix m = Translate(target);
        force->vt->place(force, &m, 0);
    }
    return 0;
}
