#include "common.h"

/* matching device: -fno-optimize-sibling-calls keeps the final call before the epilogue. */

typedef long long Pair __attribute__((vector_size(16)));
typedef struct { u8 pad[32]; s128 vector; u8 gap[44]; s32 y; } Actor;
typedef struct { u8 pad[32]; Actor *actor; u8 gap[27]; u8 flag; u8 gap40[4]; s32 state; } Action;
extern const char D_0070FA50[], D_0070FA70[], D_0070FA88[], D_0070FAA0[];
void PlayerEffects_startLoopAt(void *, const char *, s128, s32);

static inline s128 withY(s128 v, s32 y)
{
    s128 xy;
    /* matching device: pextlw inserts the scalar into the second lane. */
    __asm__("pextlw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(v));
    Pair hi = __builtin_mips5900_pcpyud((Pair)v, (Pair)v);
    return (s128)__builtin_mips5900_pcpyld(hi, (Pair)xy);
}

/* When movement starts or stops, selects the fast or idle motor loop appropriate to the surface or underwater. */
void PlayerSwimming_setMotorSound(Action *action, u8 on)
{
    Actor *actor = action->actor;
    const char *name;
    if (on) {
        if (action->state == 1)
            return;
        action->state = 1;
        name = action->flag ? D_0070FA50 : D_0070FA70;
    } else {
        if (action->state == 2)
            return;
        action->state = 2;
        name = action->flag ? D_0070FA88 : D_0070FAA0;
    }
    PlayerEffects_startLoopAt((u8 *)actor + 0x3D0, name, withY(actor->vector, actor->y), 0);
}
