#include "common.h"
typedef struct { s32 size; s32 count; u8 *rd; u8 *wr; u8 buf[1]; } Q;
extern Q D_0076A000;
Q *QueueInit(s32 size) {
    D_0076A000.size = size; D_0076A000.count = 0; D_0076A000.rd = D_0076A000.wr = D_0076A000.buf; return &D_0076A000;
}
