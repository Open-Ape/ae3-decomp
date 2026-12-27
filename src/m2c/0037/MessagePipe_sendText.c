#include "common.h"
#include "m2c_macros.h"

M2C_UNK Octaword_fromText();
M2C_UNK MessagePipe_send();

/* Puts a message with the given text as name into the pipe of an object; a waiting message with the same name is
 * replaced. */
void MessagePipe_sendText(s32 arg0, const char *arg1) {
    u8 sp[0x20];
    Octaword_fromText(sp, arg1);
    MessagePipe_send(arg0, sp);
}
