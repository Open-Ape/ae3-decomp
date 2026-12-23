/* QueuePeekWriteDone: tty ring buffer "put" side (used by sceTtyHandler): count one more byte and advance the write
 * pointer, wrapping it back to the start of the inline buffer at its end (QueuePeekReadDone is the "get" side).
 * Built with EE GCC 2.9-ee-991111 -O2 -G0 (2.96 speculatively hoists r->buf above the branch; 991111 does not). */
#include "common.h"

typedef struct {
    s32 size;
    s32 count;
    u8 *rd;
    u8 *wr;
    u8 buf[1];
} Ring;

void QueuePeekWriteDone(Ring *r)
{
    r->count++;
    r->wr++;
    if (r->wr == r->buf + r->size)
        r->wr = r->buf;
}
