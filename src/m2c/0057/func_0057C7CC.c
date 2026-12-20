#include "common.h"

/* Inferred from the pointer array, signed count and cached quadword. */
typedef struct { u8 pad[0x30]; void *context; } Owner;
typedef struct { void **items; s32 count; } List;
typedef struct {
    void *vt;
    Owner *owner;
    u8 pad08[0x10];
    List *list;
    u8 active;
    u8 pad1D[0x23];
    s128 value;
    void *current;
} Obj;

void func_004C1B3C(void *, s128, s128, void **);
s128 func_0057C8EC(Obj *, void *);

void func_0057C7CC(Obj *self, s128 point) {
    void *hit[2];
    void *context = self->owner->context;
    s32 i;

    if (self->active) {
        if (self->current) {
            func_004C1B3C(context, point, self->value, &hit[0]);
            if (hit[0] == self->current) {
                return;
            }
        }
        self->current = self->list->items[1];
        self->value = func_0057C8EC(self, self->current);
        for (i = 2; i < self->list->count; ++i) {
            void *item = self->list->items[i];
            s128 value = func_0057C8EC(self, item);
            func_004C1B3C(context, point, value, &hit[1]);
            if (item != hit[1]) {
                break;
            }
            self->current = item;
            self->value = value;
        }
    } else {
        self->current = context;
        self->value = func_0057C8EC(self, context);
    }
}
