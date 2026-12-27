#include "common.h"
#include "game/entity/MGSBossProcEntity.h"

s32 MGSBossProcEntity_readPlayerState();
extern void (*MGSBossBeginHandlers[])(s32, void *);
extern s32 (*MGSBossUpdateHandlers[])(s32, void *, s32, s32);

void MGSBossProcEntity_update(MGSBossProcEntity *self) {
    if (MGSBossProcEntity_readPlayerState(self) != 0) {
        if (self->step < 0) {
            MGSBossBeginHandlers[self->bossKind]((s32)self->target, &self->work[0]);
            self->step = (s32) (self->step & 0x7FFFFFFF);
        }
        self->step = MGSBossUpdateHandlers[self->bossKind]((s32)self->target, &self->work[0], self->playerState, self->step);
    }
}
