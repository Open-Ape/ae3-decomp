#ifndef GAME_SYSTEM_GAME_CRC32_H
#define GAME_SYSTEM_GAME_CRC32_H

#include "common.h"

#ifdef __cplusplus
extern "C" {
#endif

/* The CRC-32 of a piece of memory, without the inversion at the end that is usual (the usual value is ~crc32(...)). Protects
 * the saved games. */
u32 crc32(const u8 *data, s32 size);

#ifdef __cplusplus
}
#endif

#endif
