#include "common.h"
#include "m2c_macros.h"

M2C_UNK Octaword_fromText();
M2C_UNK MessagePipe_take();
extern M2C_UNK D_007194A0;

/* Fetches the report that the genie is inside; returns 1 once, after which the range switch changes to its state
 * included. */
s32 MajinPipe_takeWarpin(s32 arg0) {
    u8 sp[0x20];
    Octaword_fromText(sp, &D_007194A0);
    return MessagePipe_take(arg0, sp);
}
