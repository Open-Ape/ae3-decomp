#ifndef GAME_SYSTEM_PACKED_PIXELS_H
#define GAME_SYSTEM_PACKED_PIXELS_H

#include "common.h"

/* Loops over rows of pixels. Addresses and lengths are multiples of 16 bytes; the length is never 0. */

extern "C" {

/*
 * Packs numbers of 16 bits to bytes and brings them into the range from 0 to `limit` (eight equal halves). `bytes` is the
 * length of the result. `out` may be the same as `in`: Ipicture packs its finished pictures in place (Ipicture_update).
 */
void packedPixels_shortsToBytes(u128 *out, const u128 *in, s32 bytes, u128 limit);

/*
 * Mixes two rows of pixels byte by byte: (a * first weight + b * second weight) / 256. `weights` holds the two weights, which
 * add up to 256, four times over: first in the lower half of each word, second in the upper one. `mask` is 0x00FF in each
 * half. The palettes fade with it.
 */
void packedPixels_blend(u128 *out, const u128 *a, const u128 *b, s32 bytes, u128 weights, u128 mask);

}

#endif
