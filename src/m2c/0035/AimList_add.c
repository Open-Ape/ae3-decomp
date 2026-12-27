#include "common.h"

typedef struct { int pad; void **items; int count, limit; } State;
void AimList_sortPass(State *, void *);

/* Adds a nonnull target if space remains and reorders entries by rating, returning zero if insertion fails. */
int AimList_add(State *self, void *item)
{
    int result = 0;
    if (item && self->count < self->limit) {
        self->items[self->count++] = item;
        AimList_sortPass(self, item);
        result = 1;
    }
    return result;
}
