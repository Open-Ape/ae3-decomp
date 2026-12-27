#include "common.h"

extern "C" {
extern s32 D_00697640[];
s32 SHandle_isAlive(s32);
void sound_stop(s32, s32);
}

typedef int v4si __attribute__((vector_size(16)));

/* matching device: pmaxw / pminw on two ints and the low word of the result (sll x,x,0) as asm, as in
   sound_getVolumeAt; no C form gives these instructions */
static inline v4si PMaxW(s32 a, s32 b)
{
    v4si r;
    __asm__("pmaxw %0,%1,%2" : "=r"(r) : "0"(a), "r"(b));
    return r;
}

static inline v4si PMinW(s32 a, s32 b)
{
    v4si r;
    __asm__("pminw %0,%1,%2" : "=r"(r) : "r"(a), "r"(b));
    return r;
}

static inline s32 GetXi(v4si v)
{
    s32 i;
    __asm__("sll %0,%1,0" : "=r"(i) : "r"(v));
    return i;
}

/* Puts a sound that was just started into one of the two places for lasting sounds; the sound that was there before is
 * stopped. */
extern "C" void playerEffects_setLoop(s32 *src, s32 i)
{
    s32 *slot = &D_00697640[GetXi(PMinW(GetXi(PMaxW(i, 0)), 1))];

    if (SHandle_isAlive(*slot) & 0xFF) {
        sound_stop(*slot, 0);
        *slot = 0;
    }
    *slot = *src;
}
