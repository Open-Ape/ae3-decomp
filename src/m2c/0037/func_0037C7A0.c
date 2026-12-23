#include "common.h"
#include "m2c_macros.h"

M2C_UNK Octaword_fromText();
M2C_UNK MessagePipe_take();
extern M2C_UNK D_007194A0;

s32 func_0037C7A0(s32 arg0) {
    u8 sp[0x20];
    Octaword_fromText(sp, &D_007194A0);
    return MessagePipe_take(arg0, sp);
}
