#include "common.h"

typedef void (*Callback)(void *, void *, u8 *, u8 *, u8 *);
extern Callback Keyframe_CubicInterpolators[];

/* Interpolation mode 2: smooth transition from two keys and two control postures; the number of the component decides
 * between vector and rotation. */
void Keyframe_interpolateCubic(void *self, u8 *base, int i)
{
    u8 *p = base + i * 16;
    Callback fn = Keyframe_CubicInterpolators[i];
    fn(self, self, p, p + 0x30, p + 0x60);
}
