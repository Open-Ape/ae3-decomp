#include "common.h"
#include "game/entity/parts.h"
#include "game/entity/PersonalPhoneEntity.h"

void **getGenie();
extern f32 game_pictureTime;
extern s128 D_0071A500; /* Lets the telephone spin 15 radians per second while the genie is active and stops it otherwise. */
/* "genie" */

void PersonalPhoneEntity_updateGenieSpin(PersonalPhoneEntity *self) {
    Entity *entity;
    GeniePart *genie;

    entity = getGenie();
    if ((entity != NULL) && (genie = entity->vtable->query(entity, D_0071A500), (genie != NULL))) {
        if (genie->radius > 0.0f) {
            self->f524 = (f32) (self->f524 + (game_pictureTime * 15.0f));
        } else {
            self->f524 = 0.0f;
        }
    } else {
        self->f524 = 0.0f;
    }
}
