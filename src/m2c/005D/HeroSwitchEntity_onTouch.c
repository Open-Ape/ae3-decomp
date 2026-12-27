#include "common.h"
#include "game/entity/parts.h"
#include "game/entity/HeroSwitchEntity.h"

s32 entity_existsAndIsPlayer(Entity *);
extern s128 D_00718A40; /* "iHeroSwitch" */

void HeroSwitchEntity_onTouch(HeroSwitchEntity *self, Entity *arg1) {
    if (entity_existsAndIsPlayer(arg1) != 0) {
        ((HeroSwitchPart *)arg1->vtable->query(arg1, D_00718A40))->touched = self;
        *(s32 *)&self->touchTime = 0;
    }
}
