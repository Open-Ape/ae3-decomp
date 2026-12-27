#include "common.h"
#include <string.h>

/* matching device: -O2 -G0 -fno-strict-aliasing keeps word and quadword writes in packet order. */

/* Layouts inferred from the packet writes and the vector track lookups. */
typedef union {
    s128 q;
    f32 f[4];
} QW;
typedef struct { QW row[4]; } Matrix;
typedef struct { u8 data[0x30]; u8 mode; } Material;
typedef struct { u8 data[16]; } Key;
typedef struct { u32 count, flags; Key *keys; u32 pad; } Track;
typedef struct { Material *material; u32 pad; Track *tracks; } Surface;
typedef struct { QW add, mul; u32 pad; u8 enabled; } Modifier;

extern void I3dAnimatedVector_getValueAt(Key *key, QW *out, f32 time);
extern void vu0_multiplyVectors(QW *out, QW *a, QW *b);
extern void vu0_addVectors(QW *out, QW *a, QW *b);
extern void vu0_multiplyMatrices(Matrix *out, Matrix *a, Matrix *b);
/* matching device: the last word is declared with 32 bits here; the definition takes 64 and uses the low half. */
extern u64 *dmaPacket_addTag(u64 *packet, u16 qwc, u8 tag, s64 addr, u32 vif0, s32 vif1);
extern f32 sinf(f32);
extern f32 cosf(f32);

s128 *I3dMaterialPackets_addColorsAndUv(s128 *start, Surface *surface, void *arg2, Modifier *mod, void *arg4, u8 flag, f32 time)
{
    s128 *p = start;
    u32 mode = surface->material->mode;
    QW mul, add, offset;
    Track *track;
    u32 control;
    s32 count;

    p++;
    switch (mode) {
    case 0:
        break;
    case 1:
        *(u64 *)p++ = 0xBF80000000000168ULL;
        break;
    case 2:
        *(u64 *)p++ = 0x3F80000000000168ULL;
        break;
    case 3:
        *(u32 *)p++ = 0x690;
        break;
    }

    track = surface->tracks;
    if (track->count) {
        I3dAnimatedVector_getValueAt(track->keys + 1, &mul, time);
        I3dAnimatedVector_getValueAt(track->keys, &add, time);
        if (mod && mod->enabled) {
            vu0_multiplyVectors(&mul, &mul, &mod->mul);
            vu0_multiplyVectors(&add, &add, &mod->mul);
            vu0_addVectors(&add, &add, &mod->add);
        }
        *(u32 *)p = 0xB6;
        p[1] = mul.q;
        p[2] = add.q;
        p += 3;
    } else if (mod && mod->enabled) {
        *(u32 *)p = 0xB6;
        p[1] = mod->mul.q;
        p[2] = mod->add.q;
        p += 3;
    }

    /* The second track reuses the two vectors for rotation and scale. */
    Track *next = &surface->tracks[1];
    if (next->count) {
        Matrix rotation, scaling, translation, result;
        f32 s, c, x, y;
        I3dAnimatedVector_getValueAt(next->keys + 2, &mul, time);
        I3dAnimatedVector_getValueAt(next->keys + 1, &add, time);
        I3dAnimatedVector_getValueAt(next->keys, &offset, time);
        f32 angle = mul.f[2];
        s = sinf(angle);
        c = cosf(angle);
        x = (offset.f[0] - 0.5f) / add.f[0];
        y = (offset.f[1] - 0.5f) / add.f[1];
        rotation.row[0].f[0] = c;
        rotation.row[0].f[1] = s;
        rotation.row[0].f[2] = 0;
        rotation.row[0].f[3] = 0;
        rotation.row[1].f[0] = -s;
        rotation.row[1].f[1] = c;
        rotation.row[1].f[2] = 0;
        rotation.row[1].f[3] = 0;
        rotation.row[2].q = 0;
        rotation.row[2].f[2] = 1;
        rotation.row[3].f[0] = 0.5f;
        rotation.row[3].f[1] = 0.5f;
        rotation.row[3].f[2] = 0;
        rotation.row[3].f[3] = 1;
        memset(&scaling, 0, sizeof(scaling));
        scaling.row[0].f[0] = add.f[0];
        scaling.row[1].f[1] = add.f[1];
        scaling.row[2].f[2] = add.f[2];
        scaling.row[3].f[3] = 1;
        memset(&translation, 0, sizeof(translation));
        translation.row[0].f[0] = 1;
        translation.row[1].f[1] = 1;
        translation.row[2].f[2] = 1;
        translation.row[3].f[0] = x;
        translation.row[3].f[1] = y;
        translation.row[3].f[3] = 1;
        vu0_multiplyMatrices(&result, &rotation, &scaling);
        vu0_multiplyMatrices(&result, &result, &translation);
        s128 *rows = p + 1;
        *(u32 *)p = 0x389;
        rows[0] = result.row[0].q;
        rows[1] = result.row[1].q;
        rows[2] = result.row[2].q;
        rows[3] = result.row[3].q;
        p += 5;
    }

    count = p - start - 1;
    dmaPacket_addTag((u64 *)start, count + 1, 0x60, 0, 0x01000101,
                  count ? 0x6C0001CA | (count << 16) : 0);
    control = 0x40224000;
    if (mode != 3)
        control = 0x40264000;
    if (arg4)
        control |= 0x80000;
    if (arg2)
        control |= 0x100000;
    ((u32 *)p)[0] = 0x60030000 | (count + 0x1CA);
    ((u32 *)p)[1] = flag ? 0x3DE : 0x3DC;
    ((u32 *)p)[2] = control;
    ((u32 *)p)[3] = 0;
    p++;
    /* matching device: finish the packet before restoring the saved registers. */
    __asm__ __volatile__("" : : : "memory");
    return p;
}
