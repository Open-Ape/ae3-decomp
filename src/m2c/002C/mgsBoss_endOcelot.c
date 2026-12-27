#include "common.h"

typedef struct { u128 a, b; } Name;
extern Name D_006F9AA0;
void mgsPlayer_setCollisionFilter(s32);
void mgsCamera_ignoreObject(s32);
void mgsCamera_endView(s32, s32);

/* Ends the last fight, probably against the Ocelot monkey, and gives the picture back to the normal camera. */
void mgsBoss_endOcelot(void)
{
    mgsPlayer_setCollisionFilter(0);
    mgsCamera_ignoreObject(0);
    Name name = D_006F9AA0;
    mgsCamera_endView((s32)&name, 2);
}
