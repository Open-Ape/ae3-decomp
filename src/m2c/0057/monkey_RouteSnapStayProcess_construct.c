#include "common.h"

/* Inferred from the count and the 32-byte entries consumed by the two slots. */
typedef struct {
    u8 pad[0x48];
    s128 *data;
    s32 count;
} Source;

typedef struct {
    void *table;
    s32 actor, value, state;
    Source *source;
    void *first;
    u8 pad18[8];
    void *second;
    u8 pad24[12];
    s128 matrix[4];
} Object;

extern u8 monkey_RouteSnapStayProcess_vtable[];
void TriggerWatch_construct(void **);
void TriggerWatch_setName(void **, void *);
void SnapWatch_setName(void **, const s128 *);
void SnapWatch_setNameAndMark(void **, void *, s128);
void Matrix_construct(void *);

/* Prepares staying fixed to an object: the point names the trigger for the release, the object and its mark; without a
 * mark name it is snap. */
void monkey_RouteSnapStayProcess_construct(Object *self, s32 actor, Source *src)
{
    self->value = 0;
    void **first = &self->first;
    self->table = monkey_RouteSnapStayProcess_vtable;
    Object *dst = self;
    /* matching device: address the second slot through the saved receiver. */
    __asm__("" : "+r"(dst));
    /* matching device: keep the table write ahead of the actor and state stores. */
    __asm__ volatile("" ::: "memory");
    /* matching device: separate the two slot address calculations. */
    while (0) {}
    void **second = &dst->second;
    self->actor = actor;
    dst->source = src;
    dst->state = 0;
    TriggerWatch_construct(first);
    dst->second = 0;
    Matrix_construct(dst->matrix);

    if (src->count > 0)
        TriggerWatch_setName(first, src->data);

    s32 count = src->count;
    if (count >= 3) {
        s128 *data = src->data;
        SnapWatch_setNameAndMark(second, data + 2, data[4]);
        return;
    }
    if (count == 2)
        SnapWatch_setName(second, src->data + 2);
}
