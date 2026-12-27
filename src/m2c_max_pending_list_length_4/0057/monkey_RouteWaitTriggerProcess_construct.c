#include "common.h"

/* The source has a data pointer at 0x48 followed by a count. */
typedef struct {
    u8 pad00[0x48];
    void *data;
    s32 count;
} Source;

typedef struct {
    void *table;
    s32 actor;
    f32 value;
    s32 state;
    Source *source;
    void *item;
} Object;

void TriggerWatch_construct(void **);
void TriggerWatch_setName(void **, void *);
extern u8 monkey_RouteWaitTriggerProcess_vtable[];

/* Prepares waiting at a route point for the trigger named there. */
/* matching device: --param max-pending-list-length=4 preserves the initialization order. */
void monkey_RouteWaitTriggerProcess_construct(Object *self, s32 actor, Source *src)
{
    Object *dst = self;
    dst->value = 0;
    /* matching device: keep the first clear before the table setup. */
    __asm__("" : "+r"(dst) : "m"(self->value));
    dst->state = 0;
    self->table = monkey_RouteWaitTriggerProcess_vtable;
    /* matching device: keep the actor store ahead of the saved source pointer. */
    __asm__("" : "+r"(actor));
    self->actor = actor;
    dst->source = src;
    TriggerWatch_construct(&self->item);
    if (src->count != 0)
        TriggerWatch_setName(&self->item, src->data);
}
