#include "demo_player.h"

void DemoPlayer_setHalted(DemoPlayer *, u8 halt);

/* Halts the scene or lets it play on. */
void realTimeDemo_setHalted(u8 halt)
{
    DemoPlayer_setHalted(D_00649DB0, halt);
}
