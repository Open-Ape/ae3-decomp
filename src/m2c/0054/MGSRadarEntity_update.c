#include "common.h"
#include "game/entity/MGSRadarEntity.h"

s32 mgsStage_getAlertState(void);

void MGSRadarEntity_update(MGSRadarEntity *self) {
    if (mgsStage_getAlertState() == 2) {
        self->darkness += 8;
        if (self->darkness > 128) {
            self->darkness = 128;
        }
    } else {
        self->darkness -= 4;
        if (self->darkness < 32) {
            self->darkness = 32;
        }
    }
    self->time++;
}
