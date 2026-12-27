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

/* matching device: give the guard byte of each static table its address name. */
asm("D_0073BA30 = _ZGVZ24colorFlash_getDamageKeysE6stages");
asm("D_0073BB20 = _ZGVZ24colorFlash_getEnergyKeysE6stages");

/* Returns the colors of the short red and white flash of something that was hit: seven steps with their lengths in
 * frames. */
extern "C" const Stage *colorFlash_getDamageKeys()
{
    /* matching device: the label gives the table its address name. */
    static const Stage stages[7] asm("D_0073BA40") = {
        { Color(0.5f, 0.25f, 0.25f, 0.5f), 2 },
        { Color(1.0f, 0.0f, 0.0f, 0.8f), 2 },
        { Color(1.0f, 1.0f, 1.0f, 1.0f), 2 },
        { Color(0.1f, 0.1f, 0.1f, 0.9f), 1 },
        { Color(0.5f, 0.25f, 0.25f, 0.6f), 2 },
        { Color(0.75f, 0.5f, 0.5f, 0.75f), 6 },
        { Color(1.0f, 1.0f, 1.0f, 0.0f), -1 },
    };
    return stages;
}

/* Returns the colors of the greenish flash of the player when an energy item is collected: seven steps with their
 * lengths in frames. */
extern "C" const Stage *colorFlash_getEnergyKeys()
{
    /* matching device: the label gives the table its address name. */
    static const Stage stages[7] asm("D_0073BB30") = {
        { Color(0.5f, 1.0f, 0.6f, 0.9f), 4 },
        { Color(1.0f, 1.0f, 1.0f, 0.95f), 2 },
        { Color(0.9f, 1.0f, 0.5f, 0.9f), 2 },
        { Color(1.0f, 1.0f, 1.0f, 0.8f), 3 },
        { Color(0.6f, 1.0f, 0.9f, 0.8f), 3 },
        { Color(0.5f, 1.0f, 0.4f, 0.5f), 12 },
        { Color(0.8f, 0.8f, 0.8f, 0.0f), -1 },
    };
    return stages;
}
