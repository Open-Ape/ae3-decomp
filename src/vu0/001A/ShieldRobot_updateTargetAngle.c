/* Inferred from the matrix multiply and the angle of the normalized XZ projection. */
#include "common.h"
#include "m2c_macros.h"
#include "game/enemies/ShieldRobot.h"

typedef float Vec __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));
typedef struct Mat276 { u128 row[4]; } Matrix;

f32 shieldRobot_angleOfZX(f32, f32);
s128 entity_getNearestTargetPoint(s32, s128);
Matrix *Puppet_getMatrix(void *);
Matrix *Matrix_invert(Matrix *, Matrix *);
void Matrix_construct(void *);

/* matching device: vf0 supplies the homogeneous coordinate. */
register Vec unit asm("vf0");

static inline f32 GetX(s128 v)
{
    f32 lane;
    /* matching device: read the low lane as a float through an integer register. */
    __asm__("sll %0,%1,0" : "=r"(lane) : "r"(v));
    return lane;
}

static inline s128 High(s128 x, s128 y)
{
    return (s128)__builtin_mips5900_pcpyud((Pair)x, (Pair)y);
}

void ShieldRobot_updateTargetAngle(ShieldRobot *self)
{
    Matrix m, tmp;
    Matrix *base = Puppet_getMatrix(self->model);
    Matrix_construct(&tmp);
    Matrix *src = Matrix_invert(&tmp, base);
    m.row[0] = src->row[0];
    m.row[1] = src->row[1];
    m.row[2] = src->row[2];
    m.row[3] = src->row[3];

    void *actor = self->model;
    Vec p = (Vec)entity_getNearestTargetPoint((s32)self->tracker, M2C_FIELD(actor, s128 *, 0x40));
    Vec t = __builtin_mips5900_vmulbc(15, (Vec)m.row[0], p, 1, (Vec)m.row[0]);
    t = __builtin_mips5900_vmaddbc(15, t, (Vec)m.row[1], p, 2, (Vec)m.row[1]);
    t = __builtin_mips5900_vmaddbc(15, t, (Vec)m.row[2], p, 4, (Vec)m.row[2]);
    t = __builtin_mips5900_vmaddbc(15, t, (Vec)m.row[3], unit, 8, (Vec)m.row[3]);

    s128 projected = (s128)t;
    s128 low;
    /* matching device: retain X and clear Y. */
    __asm__("pextlw %0,%1,%2" : "=r"(low) : "r"(0), "r"(projected));
    s128 flat = (s128)__builtin_mips5900_pcpyld(__builtin_mips5900_pcpyud((Pair)projected, (Pair)projected), (Pair)low);
    Vec v = (Vec)flat;
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 length = __builtin_sqrtf(GetX((s128)d));
    if (length > 1e-10f)
        flat = (s128)__builtin_mips5900_vmulf(15, v, 1.0f / length, d);

    self->target = shieldRobot_angleOfZX(GetX(High(flat, 0)), GetX(flat));
}
