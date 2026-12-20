#include "common.h"

/* The two sets of flags are inferred from the threshold checks. */
struct State {
    u8 pad[4];
    bool b4, b5, b6, b7, b8, b9, bA;
    bool bB, bC;
    f32 total, value, low, high;
};
extern "C" f32 D_00630250, D_00630254, D_00630258;

extern "C" void func_0010A590(State *s, f32 x)
{
    s->value = x;
    if (s->bC && s->high != 0.0f) {
        s->total += x;
        s->high = D_00630254;
        s->b4 = true;
        s->b6 = true;
        if (s->total >= D_00630258) {
            s->b9 = false;
            s->bA = true;
            s->b7 = true;
            s->b8 = true;
        }
    } else if (!s->bB) {
        s->b4 = true;
        s->b6 = true;
        s->low = D_00630250;
        s->high = D_00630254;
        s->bA = false;
    clear:
        s->b9 = false;
    } else {
        s->high = D_00630254;
        s->b4 = true;
        s->b6 = true;
        s->b7 = true;
        if (x < 5.0f) {
            s->bA = false;
            s->b5 = false;
            goto clear;
        } else {
            s->b8 = true;
            if (x < 14.0f) {
                s->b9 = true;
                s->bA = false;
                s->b5 = true;
            } else {
                s->b5 = false;
                s->b9 = false;
                /* matching device: finish clearing both flags before setting bA. */
                asm volatile("" : : : "memory");
                s->bA = true;
            }
        }
    }
}
