#include "common.h"

struct Anim {
    u8 pad[8];
    f32 length;
};

struct Model {
    Anim *anim;
};

struct Part {
    u8 pad[0x9C];
    u8 *frames;
};

extern "C" s32 Layout_getPicture(Model *, s32);

extern "C" u8 *Layout_getOpacityKey(Model *m, s32 part, f32 t)
{
    /* matching device: keep the lower bound in f3 */
    register f32 zero asm("$f3") = 0.0f;
    /* matching device: set the upper bound in f1 */
    register f32 last asm("$f1") = m->anim->length - 1.0f;

    /* matching device: retain the upper bound through the comparison */
    __asm__("" : "+f"(last));
    f32 v = t <? last;
    if (t < zero)
        v = zero;
    return ((Part *)Layout_getPicture(m, part))->frames + (s32)v * 8;
}
