#include "common.h"
/* func_001DEED8: builds a rectangle (x0,y0,x1,y1 in 12.4 fixed point) from self->x/y (cells of 32) and
 * the size at self->p8->sub, adjusted by the two per-id offset getters func_001DEEC0 / func_001EA82C.
 * The second getter goes through an inline wrapper that zeroes the outputs through its pointer parameters
 * (address pseudos like an array), while the outputs themselves are scalars: their loads after the call are
 * then known not to alias the Rect stores, so all four reload into t7 like retail. */

typedef struct {
    u8 pad[0x30];
    s32 w;
    s32 h;
} Sub28;

/* The sheet class of src/cpp_nzd/001D/tile_cache_insert.cpp. */
typedef struct {
    u8 pad[0x1C];
#ifndef VERSION_SCPS_15096
    s32 f1C;    /* not in the Japanese version: what follows is 4 bytes lower there */
#endif
    s32 id;     /* 0x20: serial number */
    u8 pad24[4];
    Sub28 *sub; /* 0x28 */
} Sub8;

typedef struct {
    u8 pad[8];
    Sub8 *p8;
    s32 x;
    s32 y;
} Self;

void func_001DEEC0(s32 id, s32 *a, s32 *b, s32 *c, s32 *d);
void func_001EA82C(s32 id, s32 *a, s32 *b, s32 *c, s32 *d);

static inline void getofs(s32 id, s32 *a, s32 *b, s32 *c, s32 *d)
{
    *a = 0;
    *b = 0;
    *c = 0;
    *d = 0;
    func_001EA82C(id, a, b, c, d);
}

typedef struct { s32 x0; s32 y0; s32 x1; s32 y1; } Rect;

void func_001DEED8(Self *self, Rect *out, s32 id)
{
    s32 m[4];
    s32 n0, n1, n2, n3;
    s32 x, y, w, h;
    Sub28 *s;

    m[0] = 0;
    m[1] = 0;
    m[2] = 0;
    m[3] = 0;
    func_001DEEC0(id, &m[0], &m[1], &m[2], &m[3]);
    s = self->p8->sub;
    x = (self->x << 5) + m[0];
    y = (self->y << 5) + m[1];
    w = s->w + m[2];
    h = s->h + m[3];
    out->x0 = (x << 4) + 8;
    out->y0 = (y << 4) + 8;
    out->x1 = ((x + w) << 4) - 8;
#ifdef VERSION_SCPS_15096
    out->y1 = ((y + h) << 4) + 8;
#else
    out->y1 = ((y + h) << 4) - 0x18;
#endif
    getofs(id, &n0, &n1, &n2, &n3);
    out->x0 += n0;
    out->y0 += n1;
#ifdef VERSION_SCPS_15096
    out->x1 += n2;
    out->y1 += n3;
#else
    out->x1 += n2 - 0x20;
    out->y1 += n3 + 0x10;
#endif
}
