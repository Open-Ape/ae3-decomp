#include "common.h"
#include "game/entity/parts.h"

typedef struct { u8 skip; u8 pad[79]; Entity *list[16]; Entity *current; } Data;
typedef struct { u8 pad[4]; Data *data; } Object;
extern s128 D_0071AD70; /* Finds a hanger or rope that the player touches now and keeps it as target; false if there is none or he holds on
 * already. */
/* "Trigger" */

s32 PlayerGrip_findTarget(Object *self)
{
    u8 result = 0;
    s32 i;
    if (self->data->skip != 1) {
        i = 0;
        do {
            Entity *entry = self->data->list[i];
            if (entry && ((TriggerPart *)entry->vtable->query(entry, D_0071AD70))->on == 1)
                goto found;
            ++i;
        } while (i < 16);
        self->data->current = NULL;
        result = 0;
    }
done:
    return result;
found:
    self->data->current = self->data->list[i];
    result = 1;
    goto done;
}
