#include "common.h"

/* matching device: -fno-strict-aliasing keeps the source loads and stream stores interleaved. */

typedef struct {
    void *data;
    u16 stride;
    u16 count;
    u8 format;
} Source;

typedef struct {
    u32 pad0;
    u32 size;
} Delta;

typedef struct {
    Source *source;
    u32 pad4;
    Delta *delta;
    u32 padC;
} Shape;

typedef struct {
    s32 index;
    f32 weight;
} Weight;

typedef struct {
    void *data;
    u32 stride;
    u32 count;
    u32 format;
    u32 blended;
} Stream;

typedef u128 QW;

void func_003B9E60(void *shape, s32 dst, f32 time);
void func_003B9ED8(void *shape, void *dst, f32 time, f32 weight);
void func_003B9FA8(QW *dst, u32 count);
void func_003BA010(void *dst, u32 src, s32 count, f32 weight);
s32 func_003BE5F8(void);

/* Select the vertex stream of a shape: its source data, an animated copy (flag 1) or a weighted sum of several
 * shapes (flag 2), both built in buf. Returns the first free quadword after the stream. */
QW *func_003BA0C8(Stream *out, QW *buf, Shape *shapes, s32 unused, Weight *weights, s32 count, s32 flags, f32 time) {
    if (!(flags & 2)) {
        Source *source = shapes->source;
        if (!(flags & 1) || (shapes->delta->size << 8) == 0) {
            out->data = source->data;
            out->stride = source->stride;
            out->count = source->count;
            out->format = source->format;
            out->blended = 0;
        } else {
            u32 n = source->count;
            QW *dst = buf;
            buf += n;
            func_003B9E60(shapes, (s32)dst, time);
            out->data = dst;
            out->stride = n;
            out->count = n;
            out->format = 0;
            out->blended = 1;
        }
    } else {
        u32 n = shapes->source->count;
        QW *dst = buf;
        Weight *w = weights;
        Weight *end;
        s32 animated = flags & 1;
        buf = dst + n;
        out->data = dst;
        out->stride = n;
        out->count = n;
        out->format = 0;
        out->blended = 1;
        func_003B9FA8(dst, n);
        end = w + count;
        do {
            f32 weight = w->weight;
            Shape *shape = &shapes[w->index];
            if (!animated) {
                func_003BA010(dst, *(u32 *)shape->source, n, weight);
            } else {
                func_003B9ED8(shape, dst, time, weight);
            }
            w++;
        } while (w < end);
    }
    func_003BE5F8();
    return buf;
}
