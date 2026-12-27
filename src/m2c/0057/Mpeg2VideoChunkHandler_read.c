#include "common.h"

typedef struct {
    s32 a;
    s32 b;
} Entry;

extern s32 D_00696E88;
extern Entry D_00696D88[];

/* Queues a piece of video data as soon as its block has arrived, so that the decoder can fetch it; 32 places. */
void Mpeg2VideoChunkHandler_read(s32 x, s32 y, s32 a, s32 b)
{
    s32 i = D_00696E88;
    s32 n = i + 1;
    Entry *e = &D_00696D88[i];
    if (n >= 32)
        n = 0;
    /* matching device: order entry writes before updating the index */
    e->b = b;
    __asm__("" : "+r"(n) : "m"(e->a));
    e->a = a;
    D_00696E88 = n;
}
