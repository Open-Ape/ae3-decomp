#include "common.h"

/* Analog stick (0..255 per axis, centre 128) to a vector in [-1, 1] with a radial dead zone of 0.375:
 * v = (stick - 128) / 120; |v| < 0.375 gives 0, otherwise v is rescaled by (|v| - 0.375) / (|v| * 0.625) and
 * each component clamped to [-1, 1] (y stored first). C++ for the >? / <? operators (max.s / min.s).
 * The x part sits in a one-pass for (;;) { ... break; }: its loop notes are a scheduling barrier, which keeps
 * retail's order (whole y chain, then x chain) and its registers. */
extern "C" void pads_stickToVector(f32 *out, s32 x, s32 y) {
    f32 fx;
    f32 fy;
    f32 len2;
    f32 len;
    f32 ty;
    f32 tx;

    fx = (x - 128) * (1.0f / 120.0f);
    out[0] = fx;
    fy = (y - 128) * (1.0f / 120.0f);
    out[1] = fy;
    len2 = fx * fx + fy * fy;
    if (len2 < 0.140625f) {
        out[0] = out[1] = 0.0f;
        return;
    }
    len = __builtin_sqrtf(len2);
    len = (len - 0.375f) / (len * 0.625f);
    ty = fy * len; ty = ty >? -1.0f; ty = ty <? 1.0f; out[1] = ty;
    for (;;) {
        tx = fx * len; tx = tx >? -1.0f; tx = tx <? 1.0f; out[0] = tx;
        break;
    }
}
