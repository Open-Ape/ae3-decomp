#include "common.h"
#include "m2c_macros.h"
#include "quadword_pair.h"

M2C_UNK Puppet_detachModel(s32, QuadwordPair);

/* Takes an additional model away from an actor; used when another one takes its place. */
void castKeeper_detachModel(s32 arg0, s32 arg1, void *arg2) {
    Puppet_detachModel(M2C_FIELD(((arg1 * 0x10) + arg0), s32 *, 0xC), COPY_QUADWORD_PAIR(*(const QuadwordPair *)arg2));
}
