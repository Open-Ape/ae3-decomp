#include "common.h"

typedef struct { u128 a, b; } Pair;
typedef struct { Pair p; u128 c; } Entry;
typedef struct {
    Entry e[4];
    s32 count;
} Obj;

u128 func_0044BD3C(f32 x, f32 y, f32 z, f32 w);

void func_0060A0E0(Obj *self)
{
    Entry *e = self->e;
    s32 i;

    for (i = 3; i != -1; i--) {
        Pair z;
        z.a = 0;
        z.b = 0;
        e->p = z;
        e->c = func_0044BD3C(0.0f, 0.0f, 0.0f, 1.0f);
        e++;
    }
    self->count = 4;
}
