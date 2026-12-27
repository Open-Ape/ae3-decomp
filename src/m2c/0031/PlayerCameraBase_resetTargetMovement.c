#include "common.h"
#include "m2c_ee_packed.h"
#include "game/movies/PlayerCameraBase.h"

static inline s128 setW(s128 v, f32 w)
{
    /* matching device: insert the scalar as the fourth lane. */
    s128 pair = m2c_ee_ppacw_bits(w, v);
    return m2c_ee_pcpyld(m2c_ee_prot3w(pair), v);
}

typedef struct Source Source;
typedef s128 (*ReadVector)(Source *);
struct Source { ReadVector *vtable; };

/* Records the target's current position and facing as the baseline for measuring motion after construction or a reset. */
void PlayerCameraBase_resetTargetMovement(PlayerCameraBase *self)
{
    Source *src = self->target;
    s128 position = setW(src->vtable[2](src), 1.0f);
    src = self->target;
    s128 direction = setW(src->vtable[3](src), 0.0f);
    self->lastPosition = position;
    self->lastFacing = direction;
    self->direction = direction;
    self->step = 0;
}
