#include "common.h"

typedef void (*Handler)(void *, void *, void *);
extern Handler KeyInterpolators_Linear[];

/* Interpolation mode 1: straight transition between two keys; the number of the component decides between vector
 * (position, scale) and rotation. */
void Keyframe_interpolateLinear(void *self, u8 *items, s32 i)
{
    Handler h = KeyInterpolators_Linear[i];
    void *p = items + i * 16;
    h(self, self, p);
}

