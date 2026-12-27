#include "common.h"
#include "m2c_ee_packed.h"

/* A packed color. */
struct Color {
    s128 q;

    Color(f32 r, f32 g, f32 b, f32 a)
    {
        s128 low = m2c_ee_ppacw_bits(g, r);
        s128 high = m2c_ee_ppacw_bits(a, b);
        q = m2c_ee_ppacw(high, low);
    }
};

/* One step of a color sequence. A frame count of -1 ends it. */
struct Stage {
    Color color;
    s32 frames;
};

/* matching device: give the guard byte of the static table its address name. */
asm("D_0073BC10 = _ZGVZ23colorFlash_getWhiteKeysE6stages");

/* Returns the colors of a white flash that fades out, for example when the player heals or the genie appears or
 * leaves: seven steps with their lengths in frames. */
extern "C" const Stage *colorFlash_getWhiteKeys()
{
    /* matching device: the label gives the table its address name. */
    static const Stage stages[7] asm("D_0073BC20") = {
        { Color(0.5f, 0.5f, 0.5f, 0.5f), 6 },
        { Color(1.0f, 1.0f, 1.0f, 0.9f), 4 },
        { Color(1.0f, 1.0f, 1.0f, 0.6f), 4 },
        { Color(1.0f, 1.0f, 1.0f, 0.45f), 6 },
        { Color(1.0f, 1.0f, 1.0f, 0.25f), 6 },
        { Color(1.0f, 1.0f, 1.0f, 0.1f), 5 },
        { Color(1.0f, 1.0f, 1.0f, 0.0f), -1 },
    };
    return stages;
}
