#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

static inline s32 Clamp(s32 value, s32 limit)
{
    v4si hi, lo;
    s32 x, y;
    /* matching device: packed integer min and max followed by signed low-word reads */
    __asm__("pmaxw %0,%1,%2" : "=r"(lo) : "r"(value), "r"(0));
    __asm__("sll %0,%1,0" : "=r"(x) : "r"(lo));
    __asm__("pminw %0,%1,%2" : "=r"(hi) : "r"(x), "r"(limit));
    __asm__("sll %0,%1,0" : "=r"(y) : "r"(hi));
    return y;
}

extern s8 D_00697C28[];
extern u8 gameRandom[];
extern s32 Random_int(void *, s32, s32);

/* Rolls for the special escape sequence after a monkey qualifies to parry, using a percentage selected from the table. */
s32 catching_rollSpecialEscape(f32 value)
{
    s32 index = Clamp((s32)(value * 9.999999f + 0.499999f), 10);
    return Random_int(gameRandom, 0, 100) < D_00697C28[index];
}
