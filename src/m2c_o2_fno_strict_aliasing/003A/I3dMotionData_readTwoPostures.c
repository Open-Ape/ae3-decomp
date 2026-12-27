#include "common.h"

/* matching device: -fno-strict-aliasing permits both word and quadword scale stores. */
/* The position, rotation and scale layout follows the interpolator at 003AB7A8.
 * The compressed stream holds four fixed-point halfwords per entry. */
typedef struct {
    u8 pad[0x10];
    u16 flags, stride;
    u8 gap[12];
    u128 *raw;
    u32 pad24;
    u64 *packed;
    u32 pad2C;
    u8 coeff[64];
} Source;
typedef struct { u128 position, rotation; u32 scale[4]; } Pose;

typedef float v4sf __attribute__((vector_size(16)));
/* Both unpackers take the four packed halfwords as one doubleword. */
void i3d_unpackRotation(v4sf *, u64);
u128 i3d_unpackVector(u64, void *);

/* matching device: store the four 1.0f bit patterns through a single word pointer. */
static inline void unitScale(u32 *scale)
{
    scale[0] = 0x3F800000;
    scale[1] = 0x3F800000;
    scale[2] = 0x3F800000;
    scale[3] = 0x3F800000;
}

/* Reads the postures of a key and of the next one from a motion file, from packed or plain numbers. */
void I3dMotionData_readTwoPostures(Pose *a, Pose *b, u16 *keys, Source *src)
{
    u16 *other = keys + src->stride;
    u32 flags = src->flags;
    u128 *raw = src->raw;
    u64 *packed = src->packed;
    u8 *coeff = src->coeff;
    u16 i = keys[2], j = other[2];

    if (flags & 8) {
        a->position = i3d_unpackVector(packed[i], coeff);
        b->position = i3d_unpackVector(packed[j], coeff);
    } else {
        a->position = raw[i];
        b->position = raw[j];
    }
    i = keys[3];
    j = other[3];
    if (flags & 1) {
        i3d_unpackRotation((v4sf *)&a->rotation, packed[i]);
        i3d_unpackRotation((v4sf *)&b->rotation, packed[j]);
    } else {
        /* matching device: form each raw rotation address with the base on the left. */
        a->rotation = *(u128 *)((u32)raw + (i << 4));
        b->rotation = *(u128 *)((u32)raw + (j << 4));
    }
    if (flags & 2) {
        unitScale(a->scale);
        unitScale(b->scale);
    } else {
        i = keys[4];
        j = other[4];
        if (flags & 16) {
            *(u128 *)a->scale = i3d_unpackVector(packed[i], coeff + 32);
            *(u128 *)b->scale = i3d_unpackVector(packed[j], coeff + 32);
        } else {
            *(u128 *)a->scale = raw[i];
            *(u128 *)b->scale = raw[j];
        }
    }
}
