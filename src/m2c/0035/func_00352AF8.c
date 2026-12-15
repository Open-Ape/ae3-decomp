#include "common.h"

typedef struct { int pad; void * *items; int count, limit; } State;
void func_00352B48(State *, void *);

int func_00352AF8(State *self, void * item)
{
    int result = 0;
    if (item && self->count < self->limit) {
        self->items[self->count++] = item;
        func_00352B48(self, item);
        result = 1;
    }
    return result;
}
