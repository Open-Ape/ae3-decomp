#include "common.h"
#include "m2c_macros.h"
#include "quadword_pair.h"

M2C_UNK MessagePipe_send(s32, QuadwordPair);

/* Puts a named message such as disp_off into the mailbox of the model, which the model reads when it is prepared for
 * drawing. */
void EntityModel_sendMessage(s32 *arg0, void *arg1) {
    MessagePipe_send(*arg0 + 0x1A0, COPY_QUADWORD_PAIR(*(const QuadwordPair *)arg1));
}
