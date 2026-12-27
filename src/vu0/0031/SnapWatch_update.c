/* matching device: use VU0 for both matrix products. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
static inline Vec Transform(Vec a, Vec b, Vec c, Vec d, Vec v)
{
    Vec r = __builtin_mips5900_vmulbc(15, a, v, 1, a);
    r = __builtin_mips5900_vmaddbc(15, r, b, v, 2, r);
    r = __builtin_mips5900_vmaddbc(15, r, c, v, 4, r);
    return __builtin_mips5900_vmaddbc(15, r, d, v, 8, r);
}

/* The copy and the two products suggest a matrix, a position and a forward axis. */
typedef struct { u128 row[4]; } Matrix;
typedef struct {
    void *owner;
    u8 pad[12];
    Matrix m;
    Vec pos, forward;
} State;
Matrix SnapReference_getMatrix(void *);

/* Reads the current matrix, place and direction of the followed mark, once per frame; does nothing without an object. */
void SnapWatch_update(State *self)
{
    /* matching device: vf0 supplies the constant vector (0, 0, 0, 1). */
    register Vec z asm("vf0");
    if (self->owner) {
        Matrix m = SnapReference_getMatrix(self->owner);
        Vec axis;
        /* matching device: reserve the destination here. The subtract sets XYW and
         * the add sets Z from vf0, so no incoming lane contributes to the result. */
        asm volatile("" : "=j"(axis));
        axis = __builtin_mips5900_vsub(11, z, z, axis);
        axis = __builtin_mips5900_vaddbc(4, z, z, 8, axis);
        u128 a = m.row[0];
        self->m.row[0] = a;
        u128 b = m.row[1];
        self->m.row[1] = b;
        u128 c = m.row[2];
        self->m.row[2] = c;
        u128 d = m.row[3];
        self->m.row[3] = d;
        self->pos = Transform((Vec)a, (Vec)b, (Vec)c, (Vec)d, z);
        self->forward = Transform((Vec)a, (Vec)b, (Vec)c, (Vec)d, axis);
        /* matching device: keep the fourth row in vf3 for both transformations. */
        register Vec last asm("vf3") = (Vec)d;
        /* matching device: extend the row through the last product. */
        asm("" : : "j"(last));
    }
}
