#include "common.h"

extern s32 pads_states;
extern u8 D_006981F9;

/* Makes the game very slow on purpose once the up button was pressed, probably to test the sound at a low frame rate;
 * nothing calls it. */
void SoundTester_wasteTime(void)
{
    f32 t;

    if (pads_states & 4)
        D_006981F9 = 1;
    if (D_006981F9) {
        for (t = 0.0f; t < 3000000.0f; t += 1.0f)
            ;
    }
}
