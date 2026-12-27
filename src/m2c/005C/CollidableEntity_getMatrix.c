#include "common.h"
#include "name_compare.h"
#include "m2c_ee_packed.h"
#include "game/entity/CollidableEntity.h"

typedef struct Mat { u128 r[4]; } Mat;

extern s128 D_007174C0;
f32 Timer_get(void *);

s32 CollidableEntity_getMatrix(CollidableEntity *p, s128 key, Mat *out)
{
    if (1.0f < Timer_get((u8 *)&p->time)) {
        /* matching device: include/m2c_ee_packed.h compare helper (pceqw/ppach/nor/sltiu) */
        if (sameName(key, D_007174C0)) {
            *out = *(Mat *)&p->drag;
            return 1;
        }
    }
    return 0;
}
