#include "common.h"
#include "m2c_macros.h"

M2C_UNK Octaword_fromText();
M2C_UNK MessagePipe_take();
extern M2C_UNK D_007194A8;

/* Fetches the order to come out again; returns 1 once, and the genie then appears at the exit it got with the order to
 * go in. */
s32 MajinPipe_takeWarpout(s32 arg0) {
    u8 sp[0x20];
    Octaword_fromText(sp, &D_007194A8);
    return MessagePipe_take(arg0, sp);
}
