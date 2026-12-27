#include "common.h"

typedef struct { u128 a, b; } Pair;
typedef struct { Pair p; u128 c; } Entry;
typedef struct {
    Entry e[4];
    s32 count;
} Obj;

s128 simd_Vector_make(f32, f32, f32, f32);

/* Makes an empty table for four vectors with names; a rope keeps its start and end there so that others can move them. */
void VectorMap_construct(Obj *self)
{
    Entry *e = self->e;
    s32 i;

    for (i = 3; i != -1; i--) {
        Pair z;
        z.a = 0;
        z.b = 0;
        e->p = z;
        e->c = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
        e++;
    }
    self->count = 4;
}
