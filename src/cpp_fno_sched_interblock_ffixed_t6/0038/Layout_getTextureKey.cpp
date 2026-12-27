/* matching device: -fno-sched-interblock keeps the clamp separate from the two paths.
 * -ffixed-t6 reserves t6 for the current key instead of the float constant addresses. */
#include "common.h"

/* The 20-byte stride and four interpolated components suggest these local types. */
struct Key {
    f32 index, x, y, z, w;
};

struct Clip {
    u8 pad[8];
    f32 length;
};

struct Track {
    u8 pad[0xA0];
    Key *keys;
};

extern "C" {
extern Key D_00745EC8;
s32 Layout_getPicture(void **, s32);
void *memcpy(void *, const void *, unsigned int);

Key *Layout_getTextureKey(void **self, s32 slot, f32 time) {
    /* matching device: preserve the input time in f3 across clamping. */
    register f32 original asm("$f3") = time;
    Clip *clip = (Clip *)*self;
    f32 frame = time <? (clip->length - 1.0f);
    if (time < 0.0f)
        frame = 0.0f;
    s32 i = (s32)frame;
    f32 t = original - (f32)i;
    if (t * 100.0f > 0.0f) {
        Track *track = (Track *)Layout_getPicture(self, slot);
        f32 bound = frame + 0.2f;
        Clip *reload = (Clip *)*self;
        f32 len = reload->length;
        /* matching device: reuse the saved clip handle register for the key array. */
        register Key *base asm("s1") = track->keys;
        /* matching device: keep the base separate from the offset calculation. */
        asm("" : "+r"(base));
        s32 stride;
        /* matching device: reuse the clip address register for the 20-byte stride. */
        asm("addiu %0,$0,%1" : "=r"(stride) : "i"(sizeof(Key)), "0"(reload));
        s32 offset = i * stride;
        /* matching device: use the reserved t6 for the shared current address. */
        register Key *cur asm("t6") = (Key *)((u8 *)base + offset);
        /* matching device: retain the current key in s2 across memcpy. */
        register Key *key asm("s2") = cur;
        Key *next = cur;
        if (!(len <= bound))
            next++;
        /* matching device: complete the key selection before the copy. */
        asm("" : : "r"(key));
        memcpy(&D_00745EC8, key, sizeof(Key));
        D_00745EC8.x += (next->x - key->x) * t;
        D_00745EC8.y += (next->y - key->y) * t;
        D_00745EC8.z += (next->z - key->z) * t;
        D_00745EC8.w += (next->w - key->w) * t;
    } else {
        Track *track = (Track *)Layout_getPicture(self, slot);
        /* matching device: retain the frame pointer in s2 through the copy. */
        register Key *key asm("s2") = track->keys + i;
        /* matching device: complete the key selection before the copy. */
        asm("" : "+r"(key));
        memcpy(&D_00745EC8, key, sizeof(Key));
    }
    return &D_00745EC8;
}
}
