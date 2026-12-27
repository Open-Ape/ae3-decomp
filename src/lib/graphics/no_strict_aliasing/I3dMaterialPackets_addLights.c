#include "common.h"

/* matching device: -O2 -G0 -fno-strict-aliasing preserves interleaved loads and packet writes. */

/* Types inferred from vector strides in the light lists and VIF packet. */
typedef union { s128 q; u32 w[4]; f32 f[4]; } QW;
typedef struct { QW direction, color; } Directional;
typedef struct { QW data[2]; } Pair;
typedef struct { QW data[3]; } Triple;
typedef struct { QW data[4]; } Quad;
typedef struct {
    u8 pad[16];
    u32 numDir;
    Directional *dir;
    u32 numPairs;
    Pair *pairs;
    u32 numQuads;
    Quad *quads;
    u32 numA;
    Triple *a;
    u32 numB;
    Triple *b;
} Lights;
typedef struct { u8 pad[0x32]; u8 mode; } Material;
typedef struct { u8 pad[0x3E0]; QW eye; } Camera;

extern void vu0_addVectors(QW *dst, QW *a, QW *b);
extern void vu0_normalizeVector(QW *dst, QW *src);
/* matching device: the last word is declared with 32 bits here; the definition takes 64 and uses the low half. */
extern u64 *dmaPacket_addTag(u64 *packet, u16 qwc, u8 tag, s64 addr, u32 vif0, s32 vif1);

static inline void finishBatch(QW *p, u32 size)
{
    p->w[0] = 0x60018000 | size;
    p->w[1] = 0;
    p->w[2] = 0x14000001;
}

static inline void writePair(QW *p, Pair *item, u32 tag)
{
    p->w[0] = tag;
    p[1].q = item->data[0].q;
    p[2].q = item->data[1].q;
}

static inline void writeQuad(QW *p, Quad *item, u32 tag)
{
    p->w[0] = tag;
    p[1].q = item->data[0].q;
    p[2].q = item->data[2].q;
    p[3].q = item->data[1].q;
    p[4].q = item->data[3].q;
}

QW *I3dMaterialPackets_addLights(QW *p, Material *material, Camera *camera, Lights *lights)
{
    u32 mode = material->mode;
    u32 count;
    QW *start;

    if (!mode)
        goto done;
    start = p;
    /* Each batch holds the X, Y and Z components in three rows of four lanes. */
    count = lights->numDir;
    if (count) {
        u32 i = 0;
        do {
            u32 n = count - i;
            QW *dir = p + 2;
            QW *color = p + 5;
            p->w[3] = 0x6C088000;
            if (n > 4) {
                n = 4;
            } else {
                /* matching device: use the hardware zero register for both vector ranges. */
                register s128 empty asm("$0");
                __asm__("" : "=r"(empty), "+r"(dir), "+r"(color));
                dir[0].q = empty;
                dir[1].q = empty;
                dir[2].q = empty;
                color[1].q = empty;
                color[2].q = empty;
                color[3].q = empty;
                color[0].q = empty;
                /* matching device: finish clearing the last batch before selecting its mode. */
                __asm__ volatile("" : : : "memory");
            }
            switch (mode) {
            case 1: {
                u32 j;
                QW *rgb = color;
                f32 *dst;
                p[1].w[0] = 0x39;
                dst = (f32 *)dir;
                j = 0;
                do {
                    Directional *light = &lights->dir[i++];
                    dst[0] = light->direction.f[0];
                    dst[4] = light->direction.f[1];
                    dst[8] = light->direction.f[2];
                    rgb->q = light->color.q;
                    dst++;
                    rgb++;
                } while (++j < n);
                break;
            }
            case 2: {
                u32 j;
                QW *rgb = color;
                f32 *dst;
                p[1].w[0] = 0x66;
                dst = (f32 *)dir;
                j = 0;
                do {
                    QW v;
                    Directional *light = &lights->dir[i++];
                    vu0_addVectors(&v, &light->direction, &camera->eye);
                    vu0_normalizeVector(&v, &v);
                    dst[0] = v.f[0];
                    dst[4] = v.f[1];
                    dst[8] = v.f[2];
                    rgb->q = light->color.q;
                    dst++;
                    rgb++;
                } while (++j < n);
                break;
            }
            }
            QW *last = p + 9;
            last->w[0] = 0x14000008;
            last->w[1] = 0;
            last->w[2] = 0;
            p = last;
        } while (i < count);
    }

    count = lights->numPairs;
    if (count) {
        u32 i = 0;
        do {
            u32 end = i + 4;
            u32 size;
            if (end > count)
                end = count;
            size = 3 * (end - i);
            p++->w[3] = 0x6C008000 | (size << 16);
            do {
                Pair *item = &lights->pairs[i];
                switch (mode) {
                case 1:
                    writePair(p, item, 0xC8);
                    break;
                case 2:
                    writePair(p, item, 0x108);
                    break;
                }
                p += 3;
            } while (++i < end);
            finishBatch(p, size);
        } while (i < count);
    }

    count = lights->numQuads;
    if (count) {
        u32 i = 0;
        do {
            u32 end = i + 4;
            u32 size;
            if (end > count)
                end = count;
            size = 5 * (end - i);
            p++->w[3] = 0x6C008000 | (size << 16);
            do {
                Quad *item = &lights->quads[i];
                switch (mode) {
                case 1:
                    writeQuad(p, item, 0x19A);
                    break;
                case 2:
                    writeQuad(p, item, 0x212);
                    break;
                }
                p += 5;
            } while (++i < end);
            finishBatch(p, size);
        } while (i < count);
    }

/* matching device: keep the two three-vector loops inline with the same count variable. */
#define TRIPLES(num, list, code) \
    count = lights->num; \
    if (count) { \
        u32 i = 0; \
        do { \
            u32 end = i + 4; \
            u32 size; \
            if (end > count) \
                end = count; \
            size = 4 * (end - i); \
            p++->w[3] = 0x6C008000 | (size << 16); \
            do { \
                Triple *item = &lights->list[i]; \
                p->w[0] = code; \
                p[1].q = item->data[0].q; \
                p[2].q = item->data[1].q; \
                p[3].q = item->data[2].q; \
                p += 4; \
            } while (++i < end); \
            finishBatch(p, size); \
        } while (i < count); \
    }
    TRIPLES(numA, a, 0x2BC)
    TRIPLES(numB, b, 0x2E4)
#undef TRIPLES

    p->w[3] = 0;
    dmaPacket_addTag((u64 *)start, p - start, 0x10, 0, 0x01000101, start->w[3]);
    p++;
done:
    return p;
}
