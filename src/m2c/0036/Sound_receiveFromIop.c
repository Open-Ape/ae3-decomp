#include "common.h"

void FlushCache(s32);
s32 sceSifGetOtherData(void *rd, void *src, void *dest, s32 size, s32 mode);

/* Copies data from the memory of the second processor (IOP) back to main memory and waits for it; used when the sound
 * cache is exchanged. */
void Sound_receiveFromIop(s32 unused, void *dest, void *src, s32 size) {
    u8 rd[0x20];
    FlushCache(0);
    while (sceSifGetOtherData(rd, src, dest, size, 0) != 0) {
    }
}
