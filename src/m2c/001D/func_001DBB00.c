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
Pkt *func_001DB9A4(S *s, u32 size);
void func_004C594C(Req *r);
void func_004363D8(void *start, void *end);

static inline void SetOp(Flags *f, s32 v) { f->op = v; }

s32 func_001DBB00(S *s, Req *r, const char *name, s32 arg, s32 mode) {
    u32 size = (strlen(name) + 0x28) & ~0xF;
    s32 intr = DIntr();
    Pkt *p = func_001DB9A4(s, size);
    if (p == 0) {
        if (intr) {
            func_0043FBF0();
        }
        return 0;
    }
    func_004C594C(r);
    SetOp(&r->fl, 9);
    p->size = size;
    p->cmd = 9;
    p->req = (s32)r;
    {
        s32 m = s->sync ? mode | 4 : mode;
        s32 h = r->handle;
        p->arg = arg;
        p->handle = h;
        p->mode = m;
    }
    strcpy(p->name, name);
    func_004363D8(p, (u8 *)p + size - 1);
    if (intr) {
        func_0043FBF0();
    }
    return 1;
}
