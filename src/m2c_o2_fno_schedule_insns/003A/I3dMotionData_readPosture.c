#include "common.h"

/* matching device: -fno-schedule-insns keeps the index loads and scale address in the branch delay slots. */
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
typedef float v4sf __attribute__((vector_size(16)));
typedef struct {
    u128 position;
    union { u128 raw; v4sf vector; } rotation;
    union { u128 raw; u32 word[4]; } scale;
} Pose;

/* Both unpackers take the four packed halfwords as one doubleword. */
void i3d_unpackRotation(v4sf *, u64);
u128 i3d_unpackVector(u64, void *);

/* Reads the posture of one key of a motion file, from packed or plain numbers. Files without scale give 1. */
void I3dMotionData_readPosture(Pose *pose, u16 *keys, Source *src)
{
    u32 flags = src->flags;
    u8 *coeff = src->coeff;
    u64 *packed = src->packed;
    u128 *raw = src->raw;
    u16 i = keys[2];

    if (flags & 8) {
        pose->position = i3d_unpackVector(packed[i], coeff);
    } else {
        pose->position = raw[i];
    }
    i = keys[3];
    if (flags & 1) {
        i3d_unpackRotation(&pose->rotation.vector, packed[i]);
    } else {
        /* matching device: form the rotation address with the base on the left. */
        pose->rotation.raw = *(u128 *)((u32)raw + (i << 4));
    }
    u32 *scale = pose->scale.word;
    if (flags & 2) {
        pose->scale.word[0] = 0x3F800000;
        scale[3] = 0x3F800000;
        scale[1] = 0x3F800000;
        scale[2] = 0x3F800000;
    } else {
        i = keys[4];
        if (flags & 16) {
            pose->scale.raw = i3d_unpackVector(packed[i], coeff + 32);
        } else {
            pose->scale.raw = raw[i];
        }
    }
}
