#ifndef GAME_SYSTEM_GZ_INFLATE_H
#define GAME_SYSTEM_GZ_INFLATE_H

#include "common.h"

/*
 * Unpacks the packed files of the game (their names end in ".sz"), a few packed things inside the program or other files, and the
 * saved games. The packed form ("gzinf") is the unpacked size in 4 bytes and then a deflate stream without any header. GZDeflator
 * (gz_deflate.h) makes it.
 */
extern "C" {
/* The first 4 bytes of a packed file. */
s32 gzinf_getUnpackedSize(const s32 *packed);

/* Unpacks to another place in memory. Sizes in bytes; packedSize counts the first 4 bytes. Returns 0 if something is wrong. */
s32 gzinf_unpack(u8 *packed, s32 packedSize, u8 *unpacked, s32 unpackedSize);

/* Unpacks a file over itself: `data` holds packedSize bytes and has room for unpackedSize. This is how files are loaded: a large
 * file does not need memory for both forms. Errors are not reported. */
void gzinf_unpackInPlace(u8 *data, u32 packedSize, u32 unpackedSize);
}

#endif
