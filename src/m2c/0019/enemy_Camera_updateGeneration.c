#include "common.h"
#include "game/enemies/enemy_Camera.h"

s32 zak_kiz_Machine_dispatch();
struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
extern f32 game_pictureTime;

/* Counts down during Generation and requests Follow once the timer drops below zero. */
s32 enemy_Camera_updateGeneration(enemy_Camera *self, void *arg1) {
    f32 temp_f1;

    temp_f1 = self->unknown_7DC - game_pictureTime;
    self->unknown_7DC = temp_f1;
    if (temp_f1 < 0.0f) {
        zak_kiz_Machine_dispatch(arg1, 4);
    }
    return 0;
}
