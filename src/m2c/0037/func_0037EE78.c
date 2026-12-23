#include "common.h"
#include "m2c_macros.h"
#include "quadword_pair.h"

M2C_UNK MessagePipe_send(s32, QuadwordPair);

void func_0037EE78(s32 *arg0, void *arg1) {
    MessagePipe_send(*arg0 + 0x1A0, COPY_QUADWORD_PAIR(*(const QuadwordPair *)arg1));
}
