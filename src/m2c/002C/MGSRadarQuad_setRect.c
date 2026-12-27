#include "common.h"

typedef struct {
    u32 xy;
    u32 uv;
    u32 c;
} Vtx2CC;

typedef struct {
    u32 f0;
    Vtx2CC v[4];
} Quad2CC;

/* Sets a radar picture to an upright rectangle in one color; places and texture coordinates are in sixteenths of a
 * pixel. */
void MGSRadarQuad_setRect(Quad2CC *q, s32 x0, s32 y0, s32 u0, s32 v0, s32 x1, s32 y1, s32 u1, u16 v1, u32 c)
{
    u32 U0 = u0 & 0xFFFF;
    u32 X0 = (x0 - 0x8000) & 0xFFFF;
    u32 Y0 = (y0 - 0x8000) << 16;
    u32 V0 = v0 << 16;
    u32 U1 = u1 & 0xFFFF;
    u32 X1 = (x1 - 0x8000) & 0xFFFF;
    u32 Y1 = (y1 - 0x8000) << 16;
    u32 V1 = v1 << 16;

    q->v[0].xy = Y0 | X0;
    q->v[0].uv = V0 | U0;
    q->v[0].c = c;
    q->v[1].xy = Y0 | X1;
    q->v[1].uv = V0 | U1;
    q->v[1].c = c;
    q->v[2].xy = Y1 | X0;
    q->v[2].uv = V1 | U0;
    q->v[2].c = c;
    q->v[3].xy = Y1 | X1;
    q->v[3].uv = V1 | U1;
    q->v[3].c = c;
}
