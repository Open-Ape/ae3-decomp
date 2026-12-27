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

void I3dVertexCurves_getAll(void *shape, s32 dst, f32 time);
void I3dVertexCurves_addWeighted(void *shape, void *dst, f32 time, f32 weight);
void i3d_clearQuadwords(QW *dst, u32 count);
void i3d_addWeightedVectors(void *dst, u32 src, s32 count, f32 weight);
s32 i3d_flushDataCache(void);

/* Select the vertex stream of a shape: its source data, an animated copy (flag 1) or a weighted sum of several
 * shapes (flag 2), both built in buf. Returns the first free quadword after the stream. */
QW *I3dVertexStream_prepare(Stream *out, QW *buf, Shape *shapes, s32 unused, Weight *weights, s32 count, s32 flags, f32 time) {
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
            I3dVertexCurves_getAll(shapes, (s32)dst, time);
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
        i3d_clearQuadwords(dst, n);
        end = w + count;
        do {
            f32 weight = w->weight;
            Shape *shape = &shapes[w->index];
            if (!animated) {
                i3d_addWeightedVectors(dst, *(u32 *)shape->source, n, weight);
            } else {
                I3dVertexCurves_addWeighted(shape, dst, time, weight);
            }
            w++;
        } while (w < end);
    }
    i3d_flushDataCache();
    return buf;
}
