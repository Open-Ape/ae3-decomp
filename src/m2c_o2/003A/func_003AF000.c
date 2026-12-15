#include "common.h"

typedef struct { u8 pad[8]; u8 *base; } Table;
typedef struct { u8 pad[0x18]; Table *table; } State;

int func_003AF000(State *self, int index, f32 delta)
{
    u8 *base = self->table->base;
    u8 *e = base + index * 16;
    f32 *p = *(f32 **)e;
    if (p)
        *p += delta;
    return 0;
}
