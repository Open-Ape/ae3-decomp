/* matching device: -fno-builtin keeps the two memcpy calls, and
 * -fno-sched-interblock isolates the fractional and integer paths. */
#include "common.h"

/* The eight-byte stride and three interpolated halfwords suggest this layout. */
struct Key {
    s16 index, x, y, z;
};

struct Clip {
    u8 pad[8];
    f32 length;
};

struct Track {
    u8 pad[0xA8];
    Key *keys;
};

extern "C" {
extern Key D_00745EF0;
s32 Layout_getPicture(void **, s32);
void *memcpy(void *, const void *, unsigned int);

Key *Layout_getPackedPlaceKey(void **self, s32 slot, f32 time)
{
    static const f32 unit = 1.0f;
    static const f32 scale = 100.0f;
    static const f32 margin = 0.2f;

    /* matching device: keep the lower bound in f3. */
    register f32 zero asm("$f3") = 0.0f;

    /* matching device: use t5 for the constant addresses, leaving t7 for the clip. */
    register const f32 *unitPtr asm("t5") = &unit;
    asm("" : "+r"(unitPtr));
    f32 one = *unitPtr;
    Clip *clip = (Clip *)*self;

    /* matching device: keep the upper bound in f1. */
    register f32 last asm("$f1") = clip->length - one;
    f32 frame = time <? last;
    if (time < zero)
        frame = zero;
    s32 i = (s32)frame;
    f32 t = frame - (f32)i;
    /* matching device: finish the fraction before loading the scale through t5. */
    register const f32 *scalePtr asm("t5") = &scale;
    asm("" : "+r"(scalePtr) : "f"(t));
    if (t * *scalePtr > zero) {
        Track *track = (Track *)Layout_getPicture(self, slot);
        /* matching device: reuse t5 for the margin while reloading the clip. */
        register const f32 *marginPtr asm("t5") = &margin;
        asm("" : "+r"(marginPtr));
        f32 bound = frame + *marginPtr;
        f32 len = ((Clip *)*self)->length;
        /* matching device: keep the key base in s2 through the interpolation. */
        register Key *base asm("s2") = track->keys;

        /* matching device: delay the eight-byte stride until the bound is ready. */
        u32 shift;
        asm("sll %0,%1,3" : "=r"(shift) : "r"(i), "f"(bound));
        Key *key = (Key *)((u8 *)base + shift);

        Key *next = key;
        if (!(len <= bound))
            next++;
        memcpy(&D_00745EF0, key, sizeof(Key));
        D_00745EF0.x += (s32)((next->x - key->x) * t);
        D_00745EF0.y += (s32)((next->y - key->y) * t);
        D_00745EF0.z += (s32)((next->z - key->z) * t);
    } else {
        Track *track = (Track *)Layout_getPicture(self, slot);
        /* matching device: use s2 for the selected key on the integer path. */
        register Key *key asm("s2") = track->keys + i;
        asm("" : "+r"(key));
        memcpy(&D_00745EF0, key, sizeof(Key));
    }
    return &D_00745EF0;
}
}
