#include "common.h"
#include "game/enemies/Gunpod.h"

extern "C" f32 game_pictureTime;

static inline void Decay(f32 &t)
{
    if (t == 0.0f) {
        return;
    }
    if (t < 0.0f) {
        t += game_pictureTime;
        if (0.0f < t) {
            t = 0.0f;
        }
    } else {
        f32 zero = 0.0f;
        t = zero >? (t - game_pictureTime);
    }
}

extern "C" {
void Puppet_update(void *m) throw();
void Gunpod_aim(Gunpod *o, s32 v) throw();
void Zenmai_update(void *p) throw();
}

/* Lets the waiting gun turn back to its straight position, by one radian per second, and updates its model and wind-up
 * key. */
extern "C" s32 Gunpod_updateIdle(Gunpod *self)
{
    Puppet_update(self->model);
    Decay(self->tiltX);
    Decay(self->tiltY);
    Gunpod_aim(self, 1);
    Zenmai_update(self->component);
    return 0;
}
