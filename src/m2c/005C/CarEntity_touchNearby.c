#include "common.h"
#include "game/entity/CarEntity.h"

typedef struct Hit Hit;
struct Hit { void (**vt)(Hit *, CarEntity *, s32, s32, s128); };
typedef struct Entry { Hit *hit; s32 part; } Entry;
typedef struct List { Entry *data; s32 count; u8 flag; } List;

void FoundObjects_constructInSphere(void *, s128, f32, void *, u8);
void CarInterface_clearTouched(void **);
void CarInterface_finishTouches(void **);
void EntityHitList_destruct(List *);

/* Tells every object within 10 units that the car touches it, so that range switches can enter themselves; called each
 * frame for the monkey car. */
void CarEntity_touchNearby(CarEntity *self)
{
    List list;
    s32 i;
    void **state = &self->car;
    CarInterface_clearTouched(state);
    FoundObjects_constructInSphere(&list, self->position, 10.0f, self, 1);
    for (i = 0; i < list.count; i++) {
        list.data[i].hit->vt[5](list.data[i].hit, self, 0, list.data[i].part, self->position);
    }
    CarInterface_finishTouches(state);
    EntityHitList_destruct(&list);
}
