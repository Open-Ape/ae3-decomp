/* matching device: enable VU0 for both test segments. */
#include "common.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
typedef struct {
    u8 pad[0x210];
    Vec pos, dir;
    u8 pad230[0x508];
    f32 height;
} State;
/* The two 48-byte segment tests return hit flags at offset 0x2C. */
typedef struct { u8 pad[0x2C]; u8 hit; u8 tail[3]; } Hit;
void LineHit_constructAnyRadius(Hit *, s128, s128, s32, s32, s32, f32);

static inline s128 SetY(s128 v, f32 y)
{
    s128 lo;
    /* matching device: insert the height between X and the high doubleword. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), lo);
}

/* While the player crawls, true if something is close above his front or back; he then cannot stand up and the view
 * changes to his eyes. */
s32 MGSPlayerBody_isUnderLowCeiling(State *s)
{
    Hit first, second;
    s128 up = m2c_ee_vec4_bits(0, 5, 0, 0);
    Vec offset = __builtin_mips5900_vmulf(15, s->dir, 2.0f, s->dir);
    Vec p = __builtin_mips5900_vadd(15, s->pos, offset, offset);
    s128 start = SetY((s128)p, s->height + 1.0f);
    s128 end = (s128)__builtin_mips5900_vadd(15, (Vec)start, (Vec)up, (Vec)start);
    LineHit_constructAnyRadius(&first, start, end, 0, 0, 0, 0.0f);
    if (first.hit)
        return 1;
    offset = __builtin_mips5900_vmulf(15, s->dir, 2.0f, s->dir);
    p = __builtin_mips5900_vsub(15, s->pos, offset, offset);
    start = SetY((s128)p, s->height + 1.0f);
    end = (s128)__builtin_mips5900_vadd(15, (Vec)start, (Vec)up, (Vec)start);
    LineHit_constructAnyRadius(&second, start, end, 0, 0, 0, 0.0f);
    return second.hit != 0;
}
