#include "common.h"
#include "m2c_macros.h"
#include "quadword_pair.h"

s32 ExdbBgmDesc_findRow(u8 **, QuadwordPair);
extern void *D_00697F10;

/* Looks up a piece of background music by its name in the music table; 0 if there is none. */
void *Sound_findBgmRow(s32 arg0, void *arg1) {
    return (void *)ExdbBgmDesc_findRow(M2C_FIELD(D_00697F10, u8 ***, 0x18), COPY_QUADWORD_PAIR(*(const QuadwordPair *)arg1));
}
