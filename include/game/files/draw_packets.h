#ifndef GAME_FILES_DRAW_PACKETS_H
#define GAME_FILES_DRAW_PACKETS_H

#include "game/types.h"

/*
 * Three helpers for code that writes its own drawing packets. In the executable they stand between the start of the model
 * library and the functions of main_data.h.
 *
 * A packet is a chain of DMA tags with commands for the VIF, the unit in front of the vector processor VU1. It is written
 * from front to back: each function takes the place for the next quadword and returns the place behind what it has written.
 */

/* How the graphics chip stores the pixels of an image. */
enum PixelFormat {
    PIXEL_FORMAT_32 = 0x00,         /* red, green, blue, alpha with 8 bits each */
    PIXEL_FORMAT_16 = 0x02,
    PIXEL_FORMAT_PALETTE_8 = 0x13,  /* 8 bits: a number in a palette of 256 colors */
    PIXEL_FORMAT_PALETTE_4 = 0x14   /* 4 bits: 16 colors */
};

#ifdef __cplusplus

/* One quadword of a packet. */
union Qword {
    u64 d[2];
    u32 w[4];
    f32 f[4];
    u128 quad;
};

extern "C" {

/*
 * Draws a strip of triangles in one color; the alpha of the color makes it transparent. The function of the library for this
 * (dmaPacket_addTriangleStrip) can also take a color for each point, but it has no `view` and `depth`.
 *
 *   transform   four rows; probably from the space of the points to the screen
 *   count       number of points, at least 3
 *   texture     texture coordinates (s, t, 1, 0) for each point, or 0 for a strip without a texture
 *   color       red, green, blue, alpha as floats
 *   view        a matrix of the camera, of which the last two rows are used
 *   depth       probably how far the points are moved in the direction of the camera
 */
Qword *drawPacket_addTriangleStrip(Qword *p, const Qword *transform, u32 count, const u128 *texture, u128 color,
                                   const u128 *points, const Qword *view, f32 depth);

/* Copies an image or a palette from the memory of the game to the memory of the graphics chip. format: a PixelFormat.
 * address: where to, in units of 256 bytes. */
u64 *drawPacket_addImage(u64 *p, u32 format, u32 width, u32 height, u32 address, u8 *data);

/* Memory for data that a packet of this picture refers to, such as a palette made by the program: the next free piece of
 * the memory in which the graphics library builds the picture. size in bytes; the piece begins at a multiple of 128 bytes.
 * Nobody frees it: probably the memory is used anew for one of the next pictures. */
void *drawPacket_allocateData(s32 size);

}

#endif

#endif
