/*
 * GenieWatcher: tells an enemy when it has to dance along with the genie.
 */
#include "game/enemies/genie_watcher.h"
#include "game/entity.h"
#include "game/entity/parts.h"

extern "C" {
extern u128 D_006CF210;                 /* "genie" */
extern f32 D_0070C5B8;                  /* the greatest reach of the dance */

s32 EntityHandle_isValid(void *handle);
Entity *EntityHandle_get(void *handle);          /* the object of a handle */
void *EntityHandle_assign(void *handle, void *entity);
Entity *getGenie();                   /* the genie, or 0 */
}

static inline s32 danceOf(GeniePart *part)
{
    f32 reach = part->radius;
    if (reach >= 0.0f)
        return reach < D_0070C5B8 ? GENIE_DANCES : GENIE_FULL_REACH;
    return GENIE_RESTS;
}

static inline u8 isAlive(Entity *genie)
{
    return (u32)genie->state < ENTITY_DEAD;
}

extern "C" void GenieWatcher_update(GenieWatcher *self, const u128 *position)
{
    if (!EntityHandle_isValid(self) || !isAlive(EntityHandle_get(self))) {
        Entity *genie = getGenie();
        if (genie) {
            self->part = (GeniePart *)genie->query(D_006CF210);
        } else {
            self->part = 0;
            if (self->state == GENIE_DANCES) {
                if (self->listener)
                    self->listener->onDanceEnd(self);
                self->state = GENIE_RESTS;
            }
        }
        EntityHandle_assign(self, genie);
    }

    if (self->part) {
        s32 *state = &self->state;
        if (*state != danceOf(self->part)) {
            if (self->state == GENIE_DANCES && (danceOf(self->part) == GENIE_RESTS || danceOf(self->part) == GENIE_FULL_REACH)) {
                if (self->listener)
                    self->listener->onDanceEnd(self);
            }
            if (!(u8)self->part->contains(*position)) {
                self->state = GENIE_RESTS;
            } else {
                if (self->state == GENIE_RESTS && danceOf(self->part) == GENIE_DANCES && self->listener &&
                    !self->listener->onDanceStart(self))
                    return;
                *state = danceOf(self->part);
            }
        }
    }
}
