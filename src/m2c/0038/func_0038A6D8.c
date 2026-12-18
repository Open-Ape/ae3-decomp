#include "common.h"
typedef struct { s128 a, b; } Key;
typedef struct {
    Key first;
    f32 f;
    u8 pad[12];
    Key second, third;
    u8 flag;
} Entry;
typedef struct { Entry *items[20]; s32 count; } List;
void *_Znwj(u32);

void func_0038A6D8(List *self, const Key *a, const Key *b, const Key *c, u8 flag, f32 f)
{
    Key x, y, z;
    Entry *p;

    x = *a;
    y = *b;
    z = *c;
    p = _Znwj(sizeof(Entry));
    p->f = f;
    p->first = x;
    p->second = y;
    p->third = z;
    p->flag = flag;
    self->items[self->count++] = p;
}
