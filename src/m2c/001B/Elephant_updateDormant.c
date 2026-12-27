#include "common.h"
#include "game/entity/parts.h"
#include "game/enemies/Elephant.h"

typedef struct { s128 q[2]; } M2CBlk2;
s32 zak_zou_Machine_dispatch();
s32 stage_isSnakeGame();
void **entities_find();
extern f32 game_pictureTime;
extern M2CBlk2 D_006D5A10;
extern s128 D_006D5A30; /* With the wake timer enabled, waits for range_manmos on the mammoth outside the Snake game or for the four-second
 * countdown in all other cases. */
/* "Trigger" */

s32 Elephant_updateDormant(Elephant *self, void *arg1) {
    f32 temp_f0;
    Entity *entity;
    TriggerPart *trigger;

    if (self->timer != 0.0f) {
        if ((stage_isSnakeGame() == 0) && (self->mode == 1)) {
            entity = entities_find(({ M2CBlk2 bv_t = *(M2CBlk2 *)(&D_006D5A10); bv_t; }));
            trigger = entity->vtable->query(entity, D_006D5A30);
            if ((trigger != NULL) && (trigger->on != 0)) {
                zak_zou_Machine_dispatch(arg1, 3);
            }
        } else {
            temp_f0 = self->timer - game_pictureTime;
            self->timer = temp_f0;
            if (temp_f0 <= 0.0f) {
                zak_zou_Machine_dispatch(arg1, 3);
                self->timer = 0.0f;
            }
        }
    }
    return 0;
}
