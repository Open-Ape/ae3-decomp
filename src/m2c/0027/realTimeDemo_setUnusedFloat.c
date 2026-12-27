#include "demo_player.h"

/* Stores a number in the running demo that nothing in the game seems to use; probably left over from development. */
void realTimeDemo_setUnusedFloat(f32 value)
{
    D_00649DB0->unk0C = value;
}
