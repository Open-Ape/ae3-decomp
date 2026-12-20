#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: enable VU0 registers for vector subtraction and addition. */
typedef float Vec __attribute__((vector_size(16)));

/* Layout inferred from the matrix calls and translation at row 3. */
struct Matrix { Vec row[4]; };
struct Node {
    u8 pad[0x30];
    Vec pos, base, a, pad60, b, c;
};

extern "C" Matrix func_002746E0(Vec *, Vec *, Vec *, Vec *, Vec *);

extern "C" void func_00276154(Node *self, Vec *position, bool compensate)
{
    if (compensate) {
        Matrix prev = func_002746E0(&self->base, &self->a, &self->b, &self->c, &self->pos);
        s128 old = (s128)prev.row[3];
        Matrix next = func_002746E0(&self->base, &self->a, &self->b, &self->c, position);
        Vec delta = __builtin_mips5900_vsub(15, (Vec)old, next.row[3], (Vec)old);
        self->base = __builtin_mips5900_vadd(15, self->base, delta, self->base);
    }
    s128 value = (s128)*position;
    /* matching device: pack 1.0f into W while preserving the input XYZ lanes. */
    self->pos = (Vec)m2c_ee_pcpyld(m2c_ee_prot3w(m2c_ee_ppacw_bits(1.0f, value)), value);
}
