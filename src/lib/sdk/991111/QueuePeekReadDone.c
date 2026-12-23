/* QueuePeekReadDone: tty ring buffer "get" side: count one byte less and advance the read
 * pointer, wrapping it back to the start of the inline buffer at its end (QueuePeekWriteDone is the "put" side).
 * Built with EE GCC 2.9-ee-991111 -O2 -G0 (2.96 speculatively hoists r->buf above the branch; 991111 does not). */
#include "common.h"

typedef struct {
    s32 size;
    s32 count;
    u8 *rd;
    u8 *wr;
    u8 buf[1];
} Ring;

void QueuePeekReadDone(Ring *r)
{
    r->count--;
    r->rd++;
    if (r->rd == r->buf + r->size)
        r->rd = r->buf;
}
