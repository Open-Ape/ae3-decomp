#include "common.h"

typedef struct Flags {
    u8 f0 : 1;
    u8 op : 6;
    u8 busy : 1;
} Flags;

typedef struct Req {
    u8 lock[0xB];
    Flags fl;
    s32 result;
} Req;

typedef struct S {
    u8 pad0[0x34];
    Req reqs[1];
} S;

s32 func_001DBA64(S *s);
void func_004C594C(Req *r);
s32 sceWrite(s32 fd, const void *buf, s32 n);

static inline void SetOp(Flags *f, s32 v) { f->op = v; }
static inline void SetBusy(Flags *f, s32 v) { f->busy = v; }

s32 func_001DCCCC(S *s, s32 *slot, s32 fd, const void *buf, s32 n) {
    s32 i = func_001DBA64(s);
    s32 ok = 0;
    *slot = i;
    if (i >= 0) {
        Req *r;
        func_004C594C(&s->reqs[i]);
        SetOp(&s->reqs[*slot].fl, 8);
        i = sceWrite(fd & 0x9FFFFFFF, buf, n);
        r = &s->reqs[*slot];
        r->result = i;
        SetBusy(&s->reqs[*slot].fl, 1);
        ok = 1;
    }
    return ok;
}
