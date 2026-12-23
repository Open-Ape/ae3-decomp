#include "common.h"

typedef struct Req {
    struct Req *next;
    s32 busy;
    s32 (*func)(u32, s32, s32, s32);
    s32 arg;
} Req;

extern Req *volatile D_00771280;

s32 AlarmHandler(u32 id, s32 a1, s32 a2, Req *req)
{
    s32 ret = req->func(((u32)req << 4) | (id & 0xFE) | 1, a1, a2, req->arg);
    if (ret != 0) {
        return ret;
    }
    {
        Req *head = D_00771280;
        D_00771280 = req;
        req->next = head;
        req->busy = 0;
    }
    return -1;
}
