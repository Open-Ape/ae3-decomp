#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));

extern void *D_006981A8;
extern void *D_0064943C;
s32 SoundConfig_getListener(void *p);
v4sf SoundConfig_getPlayerPosition(void *p);
v4sf *SceneCamera_getPosition(void *p);

/* sqrt of the low word of a 128-bit value: the game inlines a helper with fixed t7/$f1 and two nops
   after mtc1 (same sequence at 14 places in retail); the sll is the recipe of boss_getDistanceToPlayer */
static inline f32 SqrtX_363D38(v4sf v)
{
    register s32 t asm("$15");
    f32 r;
    __asm__("sll %0,%1,0" : "=r"(t) : "r"(v));
    __asm__("mtc1 %1,$f1\n\tnop\n\tnop\n\tsqrt.s %0,$f1" : "=f"(r) : "r"(t) : "$f1");
    return r;
}


/* Gives the distance from a place to the listener, which is the camera or, if the options say so, the head of the
 * player. */
f32 sound_getListenerDistance(void *self, v4sf a)
{
    v4sf p;
    v4sf d;

    switch (SoundConfig_getListener(D_006981A8)) {
    case 0:
    default:
        p = *SceneCamera_getPosition(D_0064943C);
        break;
    case 1:
        p = SoundConfig_getPlayerPosition(D_006981A8);
        break;
    }
    d = __builtin_mips5900_vsub(15, a, p, d);
    d = __builtin_mips5900_vmul(15, d, d, d);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    return SqrtX_363D38(d);
}
