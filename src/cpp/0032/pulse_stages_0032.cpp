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
    Color() : q(0) {}
};

/* One step of a color sequence. A frame count of -1 ends it. */
struct Stage {
    Color color;
    s32 frames;
};

/* matching device: give the guard byte of each static table its address name. */
asm("D_00741B80 = _ZGVZ13func_00327934E6stages");
asm("D_00741C30 = _ZGVZ13func_00327A18E6stages");

extern "C" const Stage *func_00327934()
{
    /* matching device: the label gives the table its address name. */
    static const Stage stages[5] asm("D_00741B90") = {
        { Color(0.0f, 0.0f, 0.0f, 1.0f), 3 },
        { Color(1.0f, 1.0f, 1.0f, 1.0f), 2 },
        { Color(0.0f, 0.0f, 0.0f, 0.9f), 2 },
        { Color(1.0f, 1.0f, 1.0f, 0.0f), 8 },
        { Color(), -1 },
    };
    return stages;
}

extern "C" const Stage *func_00327A18()
{
    /* matching device: the label gives the table its address name. */
    static const Stage stages[5] asm("D_00741C40") = {
        { Color(1.0f, 1.0f, 1.0f, 0.5f), 10 },
        { Color(0.3f, 0.2f, 1.0f, 0.6f), 30 },
        { Color(0.4f, 0.2f, 1.0f, 0.4f), 50 },
        { Color(0.1f, 0.05f, 1.0f, 0.3f), 15 },
        { Color(1.0f, 1.0f, 1.0f, 0.0f), -1 },
    };
    return stages;
}
