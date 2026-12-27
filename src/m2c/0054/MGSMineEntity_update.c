#include "common.h"
#include "game/entity/MGSMineEntity.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
extern f32 game_pictureTime;

void MGSMineEntity_update(MGSMineEntity *self) {
    if (!((*(u8 *)&self->flags ^ 1) & 1 & 0xFF)) {
        self->timer = (f32) (self->timer - game_pictureTime);
    }
}
