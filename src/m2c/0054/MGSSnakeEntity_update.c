#include "common.h"
#include "m2c_macros.h"
#include "game/entity/MGSSnakeEntity.h"

M2C_UNK Puppet_update(s32);
void Octaword_fromText(void *, void *);
f32 MGSSnakeEntity_playMotion(void *, s32, f32);
extern f32 game_pictureTime;
extern M2C_UNK D_006FCED0;

void MGSSnakeEntity_update(MGSSnakeEntity *self) {
    u8 sp[32];
    f32 temp_f1;

    temp_f1 = self->reactionTime;
    if (temp_f1 <= 0.0f) {
        Octaword_fromText(sp, &D_006FCED0);
        MGSSnakeEntity_playMotion(self, (s32) sp, 1.0f);
    } else {
        self->reactionTime = (f32) (temp_f1 - game_pictureTime);
    }
    Puppet_update((s32)self->model);
}
