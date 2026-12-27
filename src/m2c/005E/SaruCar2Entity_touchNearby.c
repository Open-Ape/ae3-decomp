#include "common.h"
#include "game/entity/SaruCar2Entity.h"

typedef struct Hit Hit;
struct Hit { void (**vt)(Hit *, void *, s32, s32, u128); };
typedef struct Entry { Hit *hit; s32 value; } Entry;
typedef struct List { Entry *data; s32 count; s32 pad[2]; } List;

void FoundObjects_constructInSphere(void *, s128, f32, void *, u8);
void EntityHitList_destruct(List *);

/* Tells all objects within 10 units that the car touches them; called when the objects act on each other. */
void SaruCar2Entity_touchNearby(SaruCar2Entity *p)
{
    List list;
    s32 i;
    FoundObjects_constructInSphere(&list, p->position, 10.0f, p, 1);
    for (i = 0; i < list.count; i++) {
        list.data[i].hit->vt[5](list.data[i].hit, p, 0, list.data[i].value, p->position);
    }
    EntityHitList_destruct(&list);
}
