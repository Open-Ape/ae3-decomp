#include "common.h"

typedef struct { u8 pad[0x60]; float value; u8 first, second; } State;

/* Gives the life points that a stored hit takes away: its power, doubled in the kung fu costume (5) without slingshot,
 * tripled for the slingshot in the cowboy costume (2). */
int DamageRecord_getDamage(State **self)
{
    State *p = *self;
    /* matching device: keep n in $14 at initialization */
    register int n asm("$14") = (int)p->value;
    asm("" : "+r"(n));
    /* matching device: defer the addition until the second flag is tested */
    int result = 2 * n;
    if (!p->first) {
        if (p->second) {
            asm("" : "+r"(result));
            result += n;
        } else {
            result = n;
        }
    }
    return result;
}
