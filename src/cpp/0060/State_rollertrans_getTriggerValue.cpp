#include "common.h"
#include "game/entity/parts.h"

/* The two lookups take keys from the same object. The entry and result
   layouts are inferred from slot two and the float read at offset 0x10. */
typedef struct Key Key;
typedef struct {
    u8 pad[0x14];
    u8 *keys;
} Object;

extern "C" Entity *entities_find(const Key *);
extern "C" Entity *entities_findByName(const Key *);
extern s128 D_0071B200; /* How far the roller handles are turned: the larger value of up to two of them, 0 if there is none. */
/* "Trigger" */

extern "C" f32 State_rollertrans_getTriggerValue(Object *self)
{
    f32 values[2];
    f32 *out = values;
    s32 index = 0;

    values[0] = values[1] = 0.0f;
    do {
        Entity *entity = NULL;
        if (index == 0)
            entity = entities_findByName((const Key *)(self->keys + 0x180));
        else if (index == 1)
            entity = entities_find((const Key *)(self->keys + 0x1A0));
        if (entity) {
            TriggerPart *trigger = (TriggerPart *)entity->query(D_0071B200);
            if (trigger)
                *out = trigger->value;
        }
        ++index;
        ++out;
    } while (index < 2);

    return values[1] >? values[0];
}
