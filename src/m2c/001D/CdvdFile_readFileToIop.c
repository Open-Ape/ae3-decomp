#include "common.h"

u8 CdvdFile_readFileTo(s32 a0, s32 a1, s32 a2, s32 a3, s32 t0, s32 t1, u8 flag);

/* Reads a file of the archive into the memory of the second processor (IOP), whole sectors only; used for the modules
 * that are loaded at the start. */
s32 CdvdFile_readFileToIop(s32 a0, s32 a1, s32 a2, s32 a3, s32 t0, s32 t1)
{
    return CdvdFile_readFileTo(a0, a1, a2, a3, t0, t1, 1);
}
