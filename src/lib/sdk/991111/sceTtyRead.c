#include "common.h"

typedef struct TtyQueue {
    int size;
    volatile int count;
    char *rp;
    char *wp;
    char buf[1];
} TtyQueue;

typedef struct TtyState {
    u8 pad[0x18];
    TtyQueue *rq;
} TtyState;

extern TtyState D_0076A110;
extern TtyQueue *D_0076A128;
extern int QueuePeekReadDone(TtyQueue *q);

int sceTtyRead(char *buf, int len)
{
    int i = 0;

    while (i < len) {
        while (D_0076A128->count == 0)
            ;
        buf[i] = *D_0076A110.rq->rp;
        QueuePeekReadDone(D_0076A110.rq);
        if (buf[i] == '\n' || buf[i] == '\r')
            return i + 1;
        i++;
    }
    return i;
}
