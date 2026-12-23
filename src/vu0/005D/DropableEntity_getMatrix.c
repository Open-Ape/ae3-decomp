#include "common.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
typedef struct { s128 x, y, z, w; } Matrix;
typedef struct {
    u8 pad[0x3D0];
    Matrix saved;
} DropableEntity;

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
    *out = self->saved;
    y = m2c_ee_pcpyud(w, 0);
    x = m2c_ee_prot3w(y);
    z = m2c_ee_prot3w(x);

    self->saved.z = z;
    self->saved.y = y;
    /* matching device: delay the X store until after Z. */
    asm("" : "+r"(x) : "m"(self->saved.z));
    self->saved.x = x;
    self->saved.w = w;
    return 1;
}
