#include "common.h"
#include "m2c_macros.h"

M2C_UNK Octaword_fromText();
M2C_UNK MessagePipe_send();
extern M2C_UNK D_007194A8;

void func_0037C7DC(s32 arg0) {
    u8 sp[0x20];
    Octaword_fromText(sp, &D_007194A8);
    MessagePipe_send(arg0, sp);
}
