#include "common.h"

typedef struct {
    u8 pad[4];
    u8 stride;
    u8 pad5;
    u16 count;
    u16 *keys;
} Keys;

/* Finds the key of a track that is valid at a time; before the first and after the last key it gives that one, without
 * keys 0. */
u16 *I3dMotionTrack_findKey(Keys *keys, f32 *table, f32 time)
{
    s32 stride = keys->stride;
    s32 count = keys->count;
    u16 *edge, *base, *p;
    s32 step;
    if (!count)
        return NULL;
    edge = keys->keys;
    if (!edge)
        return NULL;
    if (time <= table[*edge])
        return edge;
    base = edge;
    s32 offset = (count - 1) * stride;
    edge += offset;
    if (table[*edge] <= time)
        return edge;
    p = base + (count >> 1) * stride;
    step = (count + 3) >> 2;
    for (;;) {
        s32 delta = stride * step;
        if (time < table[*p])
            p -= delta;
        else if (time <= table[p[stride]])
            break;
        else
            p += delta;
        if (step != 1)
            step >>= 1;
    }
    return p;
}
