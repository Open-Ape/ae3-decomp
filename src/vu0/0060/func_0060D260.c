/* matching device: enable VU0 vector arithmetic. */
#include "common.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
typedef struct Node {
    u8 pad[0x2C];
    void *transform;
    u128 position;
    u8 pad40[0xE0];
    struct Node *other;
} Node;

extern Vec *func_0060C088(Vec *, void *);
extern u128 func_00468E24(Vec *, u128);
extern f32 func_004748AC(Vec, Vec);

static inline u128 point(u128 v)
{
    /* matching device: pack a constant homogeneous lane without conversion. */
    return m2c_ee_pcpyld(m2c_ee_prot3w(m2c_ee_ppacw_bits(1.0f, v)), v);
}

f32 func_0060D260(Node *self)
{
    Vec m[4];
    u128 a, b;
    Vec d;
    func_0060C088(m, self->transform);
    a = func_00468E24(m, point(self->position));
    self = self->other;
    func_0060C088(m, self->transform);
    b = func_00468E24(m, point(self->position));
    d = __builtin_mips5900_vsub(15, (Vec)a, (Vec)b, (Vec)b);
    return __builtin_sqrtf(func_004748AC(d, d));
}
