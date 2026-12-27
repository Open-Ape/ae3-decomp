#include "common.h"

u8 CdvdFile_readFileTo(s32, s32, s32, s32, s32, s32, u8);

/* Reads a file of the archive on the disc into the memory of the main processor. */
s32 CdvdFile_readFile(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5) {
    return CdvdFile_readFileTo(a0, a1, a2, a3, a4, a5, 0);
}
