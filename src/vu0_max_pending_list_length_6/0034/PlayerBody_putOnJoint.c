/* matching device: enable VU0 and limit the pending list to six for the matrix stores. */
#include "m2c_ee_packed.h"

typedef float v4sf __attribute__((vector_size(16)));

/* The index scales by 64 bytes and the matrix holds four packed rows. */
typedef struct { u128 rows[4]; } Matrix;
/* matching device: keep the unit vector in VF0. */
register v4sf vz asm("vf0");
void Matrix_construct(void *);

void *Matrix_multiply(Matrix *, Matrix *, Matrix *);
void ModelNode_setMatrix(void *, Matrix *);

void PlayerBody_putOnJoint(u8 *self, void *owner, s32 idx)
{
    struct { Matrix base, tmp; } m;
    Matrix *src = (Matrix *)(self + 0x490) + idx;
    Matrix_construct(&m.tmp);
    u128 unit = m2c_ee_prot3w((u128)vz);
    u128 w = m2c_ee_pcpyud(0, unit);
    u128 y = m2c_ee_pcpyud(w, 0);
    u128 x = m2c_ee_prot3w(y);
    u128 z = m2c_ee_prot3w(x);
    m.base.rows[3] = m.tmp.rows[3] = w;
    m.base.rows[1] = m.tmp.rows[1] = y;
    m.base.rows[0] = m.tmp.rows[0] = x;
    m.tmp.rows[2] = m.base.rows[2] = z;
    if (idx == 7) {
        m.base.rows[0] = m2c_ee_vec4_bits(-1.0f, 0, 0, 0);
        m.base.rows[1] = m2c_ee_vec4_bits(0, -1.0f, 0, 0);
    }
    Matrix_construct(&m.tmp);
    Matrix_multiply(&m.tmp, src, &m.base);
    ModelNode_setMatrix(owner, &m.tmp);
}
