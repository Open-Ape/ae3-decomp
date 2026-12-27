#include "common.h"
#include "m2c_macros.h"
#include "game/entity/PersonalPhoneEntity.h"

/* One-byte EE representation of the empty visitor returned by the iterator loop. */
typedef struct { u8 unused; } Fn;
Fn EntityModels_update(void **first, void **last, Fn visit);
void PersonalPhoneEntity_updateRinging(void *);
void PersonalPhoneEntity_updateByRole(void *);
void PersonalPhoneEntity_updateMovement(void *);
void PersonalPhoneEntity_updateGenieSpin(void *);
extern const f32 game_pictureTime;
extern const f32 D_006999D4;

void PersonalPhoneEntity_update(PersonalPhoneEntity *self)
{
    void **target;
    void **last;
    void **first;

    self->updates++;
    self->f520 += game_pictureTime * D_006999D4;
    self->hitTime += game_pictureTime;
    self->f4F0 += game_pictureTime;
    last = self->modelsEnd;
    first = self->modelsBegin;
    EntityModels_update(first, last, (Fn){0});
    if (self->updates >= 4) {
        PersonalPhoneEntity_updateByRole(self);
        PersonalPhoneEntity_updateMovement(self);
        PersonalPhoneEntity_updateGenieSpin(self);
        PersonalPhoneEntity_updateRinging(self);
    }
    target = self->f490;
    M2C_FIELD(*target, void (**)(void **), 0xC)(target);
}
