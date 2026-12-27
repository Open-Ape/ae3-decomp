/* matching device: -O2 and -fforce-addr keep each address and each cleared half in its own register. */
/* Static initialization of this unit's name table (the compiler's (initialize, priority) entry).
 * Names are inferred: four empty 32-byte names and two scale factors. */
#include "common.h"

struct Name {
    u128 lo, hi;

    Name() {}
    explicit Name(s32)
    {
        hi = lo = 0;
    }
};

struct NameTable {
    Name names[4];
    f32 scaleX;
    f32 scaleY;

    void reset()
    {
        scaleX = scaleY = 1.0f;
        names[0] = names[1] = names[2] = names[3] = Name(0);
    }
};

extern "C" {
extern NameTable D_0073B3E0;

void demoLauncher_initStatics(s32 init, s32 priority)
{
    if (((priority ^ 0xFFFF) | (init ^ 1)) == 0) {
        D_0073B3E0.reset();
    }
}
}
