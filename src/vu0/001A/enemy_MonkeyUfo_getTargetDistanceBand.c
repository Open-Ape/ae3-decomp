#include "common.h"
#include "game/enemies/enemy_MonkeyUfo.h"

typedef float v4sf __attribute__((vector_size(16)));
/* lane x as float (sll x,x,0) and the game square-root helper (mtc1; nop; nop; sqrt.s) */
static inline f32 LengthX(v4sf v)
{
    f32 x, r;
    __asm__("sll %0,%1,0" : "=r"(x) : "r"(v));
    __asm__("nop\n\tnop\n\tsqrt.s %0,%1" : "=f"(r) : "f"(x));
    return r;
}

typedef struct { u8 pad[0x40]; v4sf q40; } Q;
v4sf entity_getNearestTargetPoint(void *, v4sf);

/* Groups the distance to the nearest target point into 50-unit bands, using the last band from 150 units onward. */
s32 enemy_MonkeyUfo_getTargetDistanceBand(enemy_MonkeyUfo *p) {
    v4sf d = entity_getNearestTargetPoint(p->target, ((Q *)p->model)->q40);
    s32 n;
    d = __builtin_mips5900_vsub(15, d, ((Q *)p->model)->q40, d);
    d = __builtin_mips5900_vmul(15, d, d, d);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    n = (s32)(LengthX(d) * 0.02f);
    if (n < 4) {
        return n;
    }
    return 3;
}
