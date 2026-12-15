#include "common.h"

typedef struct Flags {
    u8 f0 : 1;
    u8 op : 6;
    u8 busy : 1;
} Flags;

typedef struct Req {
    s32 unk0;
    s32 handle;
    u8 pad8[3];
    Flags fl;
    s32 result;
} Req;

typedef struct Pkt {
    u32 size;
    s32 cmd;
    s32 req;
    s32 handle;
    s32 arg;
    s32 arg2;
    s32 arg3;
    s32 mode;
    char name[1];
} Pkt;

typedef struct S {
    u8 pad0[0x2C];
    u8 sync;
} S;

u32 strlen(const char *s);
char *strcpy(char *d, const char *s);
s32 DIntr(void);
s32 func_0043FBF0(void);
u8 *func_001DB9A4(S *s, u32 size);
void func_004C594C(Req *r);
void func_004363D8(void *start, void *end);

static inline void SetOp(Flags *f, s32 v) { f->op = v; }

/* matching device: keep the incoming arg3 spill volatile. */
s32 func_001DBC28(S *s, Req *r, const char *name, s32 arg, s32 arg2, volatile s32 arg3, s32 mode) {
    u32 size = (strlen(name) + 0x30) & ~0xF;
    s32 intr = DIntr();
    Pkt *p = (Pkt *)func_001DB9A4(s, size);
    if (p == 0) {
        if (intr) {
            func_0043FBF0();
        }
        return 0;
    }
    func_004C594C(r);
    SetOp(&r->fl, 10);
    p->size = size;
    p->cmd = 10;
    p->req = (s32)r;
    {
        s32 m = s->sync ? mode | 4 : mode;
        s32 h = r->handle;
        p->arg = arg;
        /* matching device: keep the argument spill reload after the first store. */
        __asm__("" : "+m"(arg3) : "m"(p->arg));
        p->handle = h;
        p->arg2 = arg2;
        p->arg3 = arg3;
        p->mode = m;
    }
    strcpy(p->name, name);
    func_004363D8(p, (u8 *)p + size - 1);
    if (intr) {
        func_0043FBF0();
    }
    return 1;
}
