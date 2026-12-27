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

extern Vec *RopeEntity_makeLineMatrix(Vec *, void *);
extern u128 multiplyMatrixVector(Vec *, u128);
extern f32 Vector_dot(Vec, Vec);

static inline u128 point(u128 v)
{
    /* matching device: pack a constant homogeneous lane without conversion. */
    return m2c_ee_pcpyld(m2c_ee_prot3w(m2c_ee_ppacw_bits(1.0f, v)), v);
}

/* Length of a segment in the world, measured to the next segment; needed for the box with which the player touches the
 * rope. */
f32 RopeEntitySegment_getLength(Node *self)
{
    Vec m[4];
    u128 a, b;
    Vec d;
    RopeEntity_makeLineMatrix(m, self->transform);
    a = multiplyMatrixVector(m, point(self->position));
    self = self->other;
    RopeEntity_makeLineMatrix(m, self->transform);
    b = multiplyMatrixVector(m, point(self->position));
    d = __builtin_mips5900_vsub(15, (Vec)a, (Vec)b, (Vec)b);
    return __builtin_sqrtf(Vector_dot(d, d));
}
