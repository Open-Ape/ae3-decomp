#include "common.h"

/* Splits a word of the scattered file into one byte of data and the distance to the word that holds the next byte. */
void demoLibrary_unpackByteAndStep(u32 v, u8 *a, s32 *b)
{
    *a = (v & 3) << 2;
    v >>= 2;
    *b = (v & 0x3F) << 6;
    v >>= 6;
    *a = (*a | (v & 3)) << 2;
    v >>= 2;
    *b = (*b | (v & 0x3F)) << 6;
    v >>= 6;
    *a = (*a | (v & 3)) << 2;
    v >>= 2;
    *b = (*b | (v & 0x3F)) << 6;
    v >>= 6;
    *a = *a | (v & 3);
    v >>= 2;
    *b = (*b | v) - 0x800000;
}
