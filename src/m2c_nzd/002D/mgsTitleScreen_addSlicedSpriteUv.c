#include "common.h"

/* Writes a horizontal sprite that is split into 12 pieces, so a wide textured bar never needs one large primitive.
   GIF tag: 12 loops, end of packet, REGLIST, registers RGBAQ, UV, XYZ3, UV, XYZ2, NOP. Field names are inferred. */

typedef struct {
    s16 x, y;
    s32 z;
} Position;

typedef struct {
    s16 u, v;
    s32 pad;
} TexCoord;

typedef struct {
    u32 rgba;
    f32 q;
    TexCoord uv0;
    Position xyz0;
    TexCoord uv1;
    Position xyz1;
    u64 nop;
} SpritePiece;

/* matching device: a union keeps the tag stores ahead of the load of the last stack argument. */
typedef union {
    u64 l;
    u32 w[2];
} GifWord;

typedef struct {
    GifWord tag, regs;
    SpritePiece pieces[1];
} SpritePacket;

/* Appends a wide sprite to a packet, cut into 12 upright strips; places and texture coordinates are in sixteenths of a
 * pixel. */
SpritePiece *mgsTitleScreen_addSlicedSpriteUv(SpritePacket *packet, u32 color, s32 x0, s32 y0, s32 u0, s32 v0, s32 x1, s32 y1, s32 u1,
                           s32 v1) {
    SpritePiece *piece = packet->pieces;
    s32 i, stepX, stepU, nextX, nextU;

    y1 += 0x8000;
    y0 += 0x8000;
    x0 += 0x8000;
    x1 += 0x8000;
    stepX = (x1 - x0) / 12;
    stepU = (u1 - u0) / 12;
    packet->tag.l = 0x640000000000800CULL;
    packet->regs.l = 0xF53D31;
    /* matching device: an empty loop ends the scheduling region before the piece loop. */
    while (0) {}
    for (i = 0; i < 11; i++) {
        piece->xyz0.x = x0;
        piece->uv0.u = u0;
        nextU = u0 + stepU;
        nextX = x0 + stepX;
        piece->rgba = color;
        piece->q = 1.0f;
        piece->xyz0.y = y0;
        piece->xyz0.z = 0;
        piece->uv0.v = v0;
        piece->xyz1.x = nextX;
        piece->xyz1.y = y1;
        piece->xyz1.z = 0;
        piece->uv1.u = nextU;
        piece->uv1.v = v1;
        x0 = nextX;
        u0 = nextU;
        piece++;
    }
    /* The last piece ends exactly at the requested corner. */
    piece->rgba = color;
    piece->q = 1.0f;
    piece->xyz0.x = nextX;
    piece->xyz0.y = y0;
    piece->uv0.u = nextU;
    piece->uv0.v = v0;
    piece->xyz1.x = x1;
    piece->xyz1.y = y1;
    piece->uv1.u = u1;
    piece->uv1.v = v1;
    piece->xyz0.z = 0;
    piece->xyz1.z = 0;
    piece++;
    return piece;
}
