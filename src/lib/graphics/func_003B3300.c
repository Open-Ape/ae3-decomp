/* matching device: x030926 with -O2 -G0 follows the graphics routines. */
#include "common.h"

/* The two vertex arrays and corner order are inferred from the masked indices. */
typedef union {
    struct { f32 x, y, z, w; } v;
    s128 q;
} Point;
typedef struct { Point vertices[16], corners[8]; } Box;
typedef struct { s128 row[4]; } Matrix;
extern const f32 D_00720BB8[];
extern const s32 D_00720B68[];
extern u8 D_00720BA8[];
typedef f32 Vec4[4] __attribute__((aligned(16)));
/* matching device: declared on the local types; the definitions use their own vector types for the same data. */
void func_003BD690(Matrix *, void *, void *);
void func_003BD2F0(Matrix *, void *);
u64 *func_003B2AE0(u64 *, void *, void *, s32, f32 *, Vec4 *, u8 *);

u64 *func_003B3300(u64 *packet, void *view, void *parent, void *transform, f32 *color)
{
    Box box;
    Matrix world;
    s32 i;
    for (i = 0; i < 8; ++i) {
        box.corners[i].v.x = D_00720BB8[i & 1];
        box.corners[i].v.y = D_00720BB8[i & 2];
        box.corners[i].v.z = D_00720BB8[i & 4];
        box.corners[i].v.w = 1.0f;
    }

    Point *corners = box.corners;
    /* matching device: keep the corner array in its own register for the indexed copy. */
    asm("" : "+r"(corners));
    for (i = 0; i < 16; ++i)
        box.vertices[i].q = ((Point *)((u32)corners + ((u32)D_00720B68[i] << 4)))->q;
    if (parent)
        func_003BD690(&world, transform, parent);
    else
        func_003BD2F0(&world, transform);
    return func_003B2AE0(packet, view, &world, 16, color, (Vec4 *)box.vertices, D_00720BA8);
}
