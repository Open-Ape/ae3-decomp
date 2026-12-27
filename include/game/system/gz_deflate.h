#ifndef GAME_SYSTEM_GZ_DEFLATE_H
#define GAME_SYSTEM_GZ_DEFLATE_H

#include "common.h"

/*
 * Packs data into the format that gz_inflate.h reads: the unpacked size in 4 bytes, then a deflate stream without a header.
 * The game packs the text of all Variables this way, mostly behind the state of the player: for the saved games, and for copies in
 * memory that it can go back to. The class name is original.
 */
class GZDeflator {
public:
    /* Packs `size` bytes. `level` is that of zlib: 1 fast to 9 small. */
    GZDeflator(const void *source, unsigned int size, int level);
    ~GZDeflator();

    void *data;                 /* 0x00: the packed data, freed with this object */
    s32 size;                   /* 0x04: bytes of it; never set if packing has failed */
};

/* sizeof is 8. */

#endif
