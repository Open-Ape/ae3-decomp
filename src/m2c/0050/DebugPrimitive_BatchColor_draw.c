#include "common.h"

extern s128 D_006493A0[];
s128 debugDraw_passColor(s128);

/* Stores its color as the shared color for the following lines of the series; draws nothing. */
void *DebugPrimitive_BatchColor_draw(s128 *self, void *result)
{
    s128 value = self[1];
    D_006493A0[0] = debugDraw_passColor(value);
    D_006493A0[1] = debugDraw_passColor(value);
    return result;
}
