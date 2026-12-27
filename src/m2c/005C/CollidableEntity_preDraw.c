#include "common.h"
#include "name_compare.h"
#include "m2c_macros.h"
#include "game/entity/CollidableEntity.h"

s32 ModelCollision_submit(s32 *, void *);
s32 Model_setMatrix(void *, void *);
void *Model_getShapes(void *);
s32 *Model_getCollision(void *);
int SensorSet_submit(void *, s32, s32, s32);
void SensorSet_draw(void *, s32);
void OrderTarget_placeModel(void *);
void *EntityTransform_makeMatrix(void *);
s32 isDebugDisplayOn(void);
s32 MessagePipe_takeText(void *, const char *);
extern const char D_00717488[];
extern const char D_00717498[];
extern const char D_007174A0[];
extern const char D_007174A8[];

/* Event fields inferred from the four consecutive name tests. */
void CollidableEntity_preDraw(CollidableEntity *self)
{
    s32 isEmpty;
    void *events;

    self->position = (s128) self->event.position;
    OrderTarget_placeModel(&self->event.position);
    if (self->frames > 0) {
        if (self->model != NULL) {
            /* matching device: preserve both stack stores of the empty name. */
            s128 empty[2];
            empty[0] = 0;
            empty[1] = 0;
            isEmpty = sameNameAsm2(*(s128 *)&self->settings.model, 0) && sameNameAsm2(*(s128 *)((u8 *)&self->settings.model + 16), 0);

            if ((isEmpty ^ 1) != 0) {
                Model_setMatrix(self->model, EntityTransform_makeMatrix(&self->settings.transform.position));

                if (self->collides != 0) {
                    SensorSet_submit(Model_getShapes(self->model), (s32)self, -1, 0);
                    ModelCollision_submit(Model_getCollision(self->model), self);

                    if (isDebugDisplayOn() != 0) {
                        SensorSet_draw(Model_getShapes(self->model), -1);
                    }
                }
            }
        }
        events = &self->messages[0];
        if (MessagePipe_takeText(events, D_00717488)) {
            M2C_FIELD(self->model, _Bool *, 0x30) = 0;
        } else if (MessagePipe_takeText(events, D_00717498)) {
            M2C_FIELD(self->model, _Bool *, 0x30) = 1;
        } else if (MessagePipe_takeText(events, D_007174A0)) {
            self->collides = 0;
        } else if (MessagePipe_takeText(events, D_007174A8)) {
            self->collides = 1;
        }
    }
}
