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
asm("D_00741950 = _ZGVZ13func_0032338CE6stages");
asm("D_00741A00 = _ZGVZ13func_0032348CE6stages");

extern "C" const Stage *func_0032338C()
{
    /* matching device: the label gives the table its address name. */
    static const Stage stages[5] asm("D_00741960") = {
        { Color(1.0f, 1.0f, 1.0f, 0.25f), 4 },
        { Color(0.8f, 1.0f, 0.9f, 0.5f), 4 },
        { Color(0.6f, 1.0f, 0.6f, 0.9f), 15 },
        { Color(1.0f, 1.0f, 1.0f, 1.0f), 15 },
        { Color(0.8f, 1.0f, 0.9f, 0.7f), -1 },
    };
    return stages;
}

extern "C" const Stage *func_0032348C()
{
    /* matching device: the label gives the table its address name. */
    static const Stage stages[8] asm("D_00741A10") = {
        { Color(1.0f, 1.0f, 1.0f, 1.0f), 1 },
        { Color(1.0f, 1.0f, 1.0f, 1.0f), 10 },
        { Color(1.0f, 1.0f, 1.0f, 0.9f), 8 },
        { Color(1.0f, 1.0f, 1.0f, 0.75f), 5 },
        { Color(1.0f, 1.0f, 1.0f, 0.5f), 8 },
        { Color(1.0f, 1.0f, 1.0f, 0.25f), 5 },
        { Color(1.0f, 1.0f, 1.0f, 0.1f), 5 },
        { Color(), -1 },
    };
    return stages;
}
