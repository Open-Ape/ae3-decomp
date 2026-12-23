#include "common.h"

typedef struct Req {
    struct Req *next;
    s32 busy;
    u64 (*func)(u32, u64, u64, s32);
    s32 arg;
} Req;

extern Req *volatile D_00771280;

u64 AlarmHandler(u32 id, u64 a1, u64 a2, Req *req)
{
    u64 ret = req->func(((u32)req << 4) | (id & 0xFE) | 1, a1, a2, req->arg);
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
