#include "common.h"

/* The two vertex arrays and corner order are inferred from the masked indices. */
typedef union {
    struct { f32 x, y, z, w; } v;
    s128 q;
} Point;
typedef struct { Point vertices[16], corners[8]; } Box;
extern const f32 D_00720BB8[];
extern const s32 D_00720B68[];
extern u8 D_00720BA8[];
typedef f32 Vec4[4] __attribute__((aligned(16)));
u64 *dmaPacket_addPlainLineStrip(u64 *, void *, void *, s32, f32 *, Vec4 *, u8 *);

u64 *dmaPacket_addWireBox(u64 *packet, void *view, void *mat, const Point *base, const Point *size, f32 *color)
{
    Box box;
    s32 i;
    for (i = 0; i < 8; ++i) {
        box.corners[i].v.x = size->v.x * D_00720BB8[i & 1] + base->v.x;
        box.corners[i].v.y = size->v.y * D_00720BB8[i & 2] + base->v.y;
        box.corners[i].v.z = size->v.z * D_00720BB8[i & 4] + base->v.z;
        box.corners[i].v.w = 1.0f;
    }

    Point *corners = box.corners;
    /* matching device: keep the corner base separate from the stack pointer. */
    asm("" : "+r"(corners));
    const s32 *index = D_00720B68;
    Point *out = box.vertices;
    /* matching device: count down in t3 while the two cursors advance. */
    register s32 count asm("t3") = 15;
    /* matching device: the explicit byte offset keeps the base first in the address add. */
    do {
        (out++)->q = ((Point *)((u32)corners + ((u32)*index++ << 4)))->q;
    } while (--count >= 0);
    return dmaPacket_addPlainLineStrip(packet, view, mat, 16, color, (Vec4 *)box.vertices, D_00720BA8);
}
