#include "common.h"
#include "game/entity/parts.h"

typedef struct Item Item;
typedef struct {
    void (*apply)(Item *, s32);
} ItemVtbl;
struct Item {
    ItemVtbl *vt;
};

Entity *entities_findByName(void *);
extern u128 D_007176B0; /* "Trigger" */

typedef struct {
    u8 pad[0x50];
    u8 key[0x20];
    Item *off;
    Item *on;
    Item *current;
} Object;

/* Reads the trigger, chooses one of the two orders and starts it. */
void OrderWhich_start(Object *self, s32 arg)
{
    Item **cur = &self->current;
    Entity *entity = entities_findByName(self->key);
    TriggerPart *trigger = entity->vtable->query(entity, D_007176B0);
    *cur = trigger->on ? self->on : self->off;
    self->current->vt->apply(self->current, arg);
}
