#include "common.h"
#include "m2c_macros.h"

M2C_UNK Octaword_fromText();
M2C_UNK MessagePipe_send();
extern M2C_UNK D_007194A0;

/* Reports that the genie has been pulled in completely and is hidden now; the range switch that waits for it reads this. */
void MajinPipe_sendWarpin(s32 arg0) {
    u8 sp[0x20];
    Octaword_fromText(sp, &D_007194A0);
    MessagePipe_send(arg0, sp);
}
