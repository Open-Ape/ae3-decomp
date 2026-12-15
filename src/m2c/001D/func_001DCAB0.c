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
s32 sceClose(s32 fd);
s32 func_001DBEC4(S *s, Req *r, s32 fd);

static inline void SetOp(Flags *f, s32 v) { f->op = v; }
static inline void SetBusy(Flags *f, s32 v) { f->busy = v; }

s32 func_001DCAB0(S *s, s32 *slot, s32 fd) {
    s32 i = func_001DBA64(s);
    u8 hi = (fd >> 29) & 1;
    s32 ok = 0;
    *slot = i;
    if (i >= 0) {
        if (hi) {
            Req *r;
            func_004C594C(&s->reqs[i]);
            SetOp(&s->reqs[*slot].fl, 4);
            i = sceClose(fd & 0x9FFFFFFF);
            r = &s->reqs[*slot];
            r->result = i;
            SetBusy(&s->reqs[*slot].fl, 1);
            ok = 1;
        } else {
            ok = func_001DBEC4(s, &s->reqs[i], fd & 0x9FFFFFFF);
        }
    }
    return ok;
}
