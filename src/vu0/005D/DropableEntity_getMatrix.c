#include "common.h"
#include "m2c_ee_packed.h"
#include "game/entity/DropableEntity.h"

typedef float Vec __attribute__((vector_size(16)));
typedef struct { s128 x, y, z, w; } Matrix;

s32 DropableEntity_getMatrix(DropableEntity *self, s32 unused, Matrix *out)
{
    /* matching device: build the identity axes from the VU constant register. */
    register Vec unit asm("vf0");
    /* matching device: retain the copy order for the identity rows. */
    while (0) {}
    s128 w;
    /* matching device: retain separate X and Z axes through the matrix copy. */
    register s128 x asm("t3");
    s128 y;
    s128 z;

    w = m2c_ee_pcpyud(0, m2c_ee_prot3w((s128)unit));
    *out = *(Matrix *)&self->drag;
    y = m2c_ee_pcpyud(w, 0);
    x = m2c_ee_prot3w(y);
    z = m2c_ee_prot3w(x);

    self->drag[2] = z;
    self->drag[1] = y;
    /* matching device: delay the X store until after Z. */
    asm("" : "+r"(x) : "m"(self->drag[2]));
    self->drag[0] = x;
    self->drag[3] = w;
    return 1;
}
