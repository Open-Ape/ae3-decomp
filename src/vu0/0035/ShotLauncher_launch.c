/* matching device: enable VU0 for direction normalization. */
#include "common.h"

typedef int Words __attribute__((vector_size(16)));
typedef float Vec __attribute__((vector_size(16)));

/* matching device: vf0 supplies the unit numerator. */
register Vec unit asm("vf0");

/* matching device: accumulate XYZ squares before waiting on the reciprocal length. */
static inline Vec Normalize(Vec v)
{
    Vec squares = __builtin_mips5900_vmul(15, v, v, v);
    squares = __builtin_mips5900_vaddbc(11, squares, squares, 2, squares);
    squares = __builtin_mips5900_vaddbc(15, squares, squares, 4, squares);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, squares, 1));
    return __builtin_mips5900_vmulf(15, v, inv, v);
}

/* Position and direction inferred from the two spawn calls. */
typedef struct {
    u8 pad[16];
    Words position, direction;
    const char *name;
    s32 mode;
} Source;
typedef struct { u8 pad[48]; Vec position; } Target;

void **AimTarget_getEntity(void *);
void *slingshot_getName(void);
s32 getPlayer(void);
void *Bullet_create(void *, const char *, s128, s128, s32);
void *Missile_create(void *, const char *, s128, s128, Target *, s32);

/* Missile mode requires a live target, while bullet mode aims at a live target or uses the supplied direction when
 * none is available. */
void *ShotLauncher_launch(Source *self, void *handle)
{
    void *result = 0;
    Target *target = 0;
    Words direction;
    if (handle) {
        target = (Target *)AimTarget_getEntity(handle);
        if (target) {
            Vec to = target->position;
            Vec delta = __builtin_mips5900_vsub(15, to, (Vec)self->position, to);
            direction = (Words)Normalize(delta);
        }
    }
    if (!target)
        direction = self->direction;

    void *manager = slingshot_getName();
    if (self->mode == 1) {
        if (target)
            result = Missile_create(manager, self->name, (s128)self->position, (s128)direction, target, getPlayer());
    } else {
        result = Bullet_create(manager, self->name, (s128)self->position, (s128)direction, getPlayer());
    }
    return result;
}
