#include "common.h"

typedef struct { s128 pos; _Bool set; } Result;
extern Result D_00693E50;
int getPlayer(void);
void mgsStage_raiseAlert(s32);

/* Raises the alarm in Mesal Gear Solid at the place of the player, as soon as there is a player. */
s32 OrderMgsSignalAlert_run(void)
{
    if (getPlayer()) {
        mgsStage_raiseAlert(2);
        D_00693E50.pos = ((s128 *)getPlayer())[3];
        D_00693E50.set = 1;
        return 1;
    }
    return 0;
}
