/* matching device: -fno-builtin -fno-sched-interblock keeps the key copy and frame calculations in order. */
#include "common.h"

extern void *memcpy(void *, const void *, unsigned int);

typedef struct { f32 time, x, y; } Key;
typedef struct { u8 pad[0x98]; Key *keys; } Entry;
typedef struct { u8 pad[8]; f32 length; } Header;
extern Key D_00745EB8;
extern s32 Layout_getPicture(Header **, s32);

Key *Layout_getPlaceKey(Header **group, s32 index, f32 time)
{
    s32 frame = (s32)time;
    f32 t = time - frame;

    if (t * 100.0f > 0.0f) {
        Entry *entry = (Entry *)Layout_getPicture(group, index);
        f32 bound = time + 0.2f;
        f32 length = (*group)->length;
        /* matching device: keep the key array in s2 across the frame calculation. */
        register Key *base asm("s2") = entry->keys;
        /* matching device: compute the time limit before scaling the frame index. */
        asm("" : "+r"(frame) : "f"(bound));
        /* matching device: compute the selected key in t6. */
        register Key *cur asm("t6") = base + frame;
        /* matching device: share the selected key between both interpolation endpoints. */
        asm("" : "+r"(cur));
        Key *a = cur;
        Key *b = cur;
        if (!(length <= bound))
            b++;
        memcpy(&D_00745EB8, a, sizeof(Key));
        D_00745EB8.x += (b->x - a->x) * t;
        D_00745EB8.y += (b->y - a->y) * t;
    } else {
        Entry *entry = (Entry *)Layout_getPicture(group, index);
        /* matching device: preserve the register used for a. */
        register Key *a asm("s1") = entry->keys + frame;
        /* matching device: constrain the lifetime of a. */
        __asm__("" : "+r"(a));
        memcpy(&D_00745EB8, a, sizeof(Key));
    }
    return &D_00745EB8;
}
