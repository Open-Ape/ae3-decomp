#include "common.h"
#include "m2c_macros.h"

M2C_UNK Octaword_fromText();
M2C_UNK MessagePipe_send();

void func_0037D93C(s32 arg0, const char *arg1) {
    u8 sp[0x20];
    Octaword_fromText(sp, arg1);
    MessagePipe_send(arg0, sp);
}
