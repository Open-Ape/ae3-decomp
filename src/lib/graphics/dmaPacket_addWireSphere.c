#include "common.h"

/* Draws three circles of nine points around a center, one in each coordinate plane. */
typedef f32 Vec4[4] __attribute__((aligned(16)));

extern const Vec4 D_00720B30[3];

f32 cosf(f32);
f32 sinf(f32);
void vu0_copyVector(void *dst, const void *src);
u64 *dmaPacket_addPlainLineStrip(u64 *, void *, void *, s32, const f32 *, Vec4 *, u8 *);

u64 *dmaPacket_addWireSphere(u64 *packet, void *view, void *mat, const f32 *center, f32 radius)
{
    Vec4 points[10];
    s32 axis, i;

    vu0_copyVector(points[0], center);
    points[0][3] = 1.0f;
    for (axis = 0; axis < 3; axis++) {
        for (i = 1; i < 10; i++) {
            f32 angle = (i - 1) * 0.7853981853f;
            switch (axis) {
            case 0:
                points[i][0] = center[0] + cosf(angle) * radius;
                points[i][1] = center[1];
                points[i][2] = center[2] + sinf(angle) * radius;
                break;
            case 1:
                points[i][0] = center[0] + sinf(angle) * radius;
                points[i][1] = center[1] + cosf(angle) * radius;
                points[i][2] = center[2];
                break;
            case 2:
                points[i][0] = center[0];
                points[i][1] = center[1] + sinf(angle) * radius;
                points[i][2] = center[2] + cosf(angle) * radius;
                break;
            }
            points[i][3] = 1.0f;
        }
        packet = dmaPacket_addPlainLineStrip(packet, view, mat, 10, D_00720B30[axis], points, NULL);
    }
    return packet;
}
