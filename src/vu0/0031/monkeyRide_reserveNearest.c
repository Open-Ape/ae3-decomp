/* matching device: enable VU0 for the distance calculation. */
#include "common.h"
#include "game/entity/parts.h"

typedef float Vec __attribute__((vector_size(16)));
/* The 32-byte stride and virtual calls suggest named objects and an acceptance test. */
typedef struct Entry Object;
typedef struct Key { u8 data[32]; } Name;
typedef struct { u8 pad[0x48]; Name *names; s32 count; } List;
struct Entry {
    struct { void *pad[2]; MonkeyRidePart *(*find)(Object *, s128); } *vt;
    u8 pad[0x2C];
    Vec pos;
};

extern s128 D_00707750; /* "monkey_ride" */
Object *entities_find(const Name *);
f32 Vector_dot(Vec, Vec);

/* Finds the nearest vehicle of a list that still takes a monkey and reserves a seat in it; 0 if none is free. */
Object *monkeyRide_reserveNearest(s128 point, List *list)
{
    s32 n = list->count;
    if (!n)
        return 0;

    Object *objects[n];
    f32 distance[n];
    if (n > 0) {
        /* matching device: keep the name index in s7 across both calls. */
        register s32 i asm("s7") = 0;
        do {
            Object *o = objects[i] = entities_find(&list->names[i]);
            if (o) {
                Vec v = __builtin_mips5900_vsub(15, o->pos, (Vec)point, o->pos);
                distance[i] = __builtin_sqrtf(Vector_dot(v, v));
            }
        } while (++i < n);
    }

    /* Retry the nearest remaining object if the test rejects the first choice. */
    for (;;) {
        s32 best = -1;
        f32 limit = 3.4028235e38f;
        if (n > 0) {
            /* matching device: seed the scan index in t5 without pinning every increment. */
            register s32 start asm("t5") = 0;
            /* matching device: preserve the initial register through loop setup. */
            asm("" : "+r"(start));
            s32 i = start;
            do {
                if (objects[i] && distance[i] < limit) {
                    limit = distance[i];
                    best = i;
                }
            } while (++i < n);
        }
        if (best < 0)
            return 0;
        Object *o = objects[best];
        MonkeyRidePart *t = o->vt->find(o, D_00707750);
        if ((u8)t->vtable->reserve(t))
            return objects[best];
        objects[best] = 0;
    }
}
