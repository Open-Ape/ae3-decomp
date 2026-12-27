#include "demo_player.h"

/* Returns the number that the setter beside it stores in the demo, or 0 if no demo is loaded; nothing seems to ask for
 * it. */
f32 realTimeDemo_getUnusedFloat(void)
{
    return D_00649DB0 != NULL ? D_00649DB0->unk0C : 0.0f;
}
