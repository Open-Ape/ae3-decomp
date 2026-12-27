/* matching device: -fno-builtin -fno-sched-interblock keeps the key copy and frame calculations in order. */
#include "common.h"

extern void *memcpy(void *, const void *, unsigned int);

/* Inferred from the 12-byte stride and the two interpolated fields. */
typedef struct { u32 field; f32 x, y; } Key;
typedef struct { u8 pad[0xA4]; Key *keys; } Entry;
typedef struct { u8 pad[8]; f32 length; } Header;
extern Key D_00745EE0;
extern s32 Layout_getPicture(void **, s32);

Key *Layout_getScaleKey(Header **group, s32 index, f32 time)
{
    f32 last = (*group)->length - 1.0f;
    f32 capped = time;
    if (last < time)
        capped = last;
    if (time < 0.0f)
        capped = 0.0f;
    s32 frame = (s32)capped;
    f32 t = time - frame;

    if (t * 100.0f > 0.0f) {
        Entry *entry = (Entry *)Layout_getPicture((void **)group, index);
        f32 bound = time + 0.2f;
        f32 length = (*group)->length;
        /* matching device: read the base twice and keep the first load in s2. */
        register Key *base asm("s2") = ((volatile Entry *)entry)->keys;
        /* matching device: compute the two frame addresses separately. */
        register Key *cur asm("s1") = entry->keys + frame;
        register Key *nextBase asm("t7") = base + frame;
        /* matching device: finish the current address before selecting the next key. */
        asm("" : "+r"(cur));
        Key *a = cur;
        Key *b = nextBase + 1;
        if (length <= bound)
            b = a;
        memcpy(&D_00745EE0, a, sizeof(Key));
        D_00745EE0.x += (b->x - a->x) * t;
        D_00745EE0.y += (b->y - a->y) * t;
    } else {
        Entry *entry = (Entry *)Layout_getPicture((void **)group, index);
        /* matching device: keep the non-interpolated key in s1. */
        register Key *a asm("s1") = entry->keys + frame;
        /* matching device: complete the key address before the copy. */
        __asm__("" : "+r"(a));
        memcpy(&D_00745EE0, a, sizeof(Key));
    }
    return &D_00745EE0;
}
