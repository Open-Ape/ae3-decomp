/* matching device: -fno-regmove keeps the packet fields in separate registers. */
#include "common.h"

/* Packet and request layouts inferred from the command and payload stores. */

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
    s32 arg2, arg3;
#ifdef VERSION_SCPS_15096
    s32 mode;
#else
    s16 mode, flag;
#endif
    char name[];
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

/* matching device: update the operation bits without changing either flag. */
static inline void SetOp(Flags *f, s32 v) { f->op = v; }

#ifdef VERSION_SCPS_15096
/* The Japanese code is the same as in func_001DBC28, with another command number. */
s32 func_001DC33C(S *s, Req *r, const char *name, s32 arg, s32 arg2, s32 arg3, s32 mode) {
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
    SetOp(&r->fl, 11);
    p->size = size;
    p->cmd = 11;
    p->req = (s32)r;
    if (s->sync) {
        mode |= 4;
    }
    p->handle = r->handle;
    /* matching device: the two volatile stores keep the reload of arg3 behind the first one. */
    ((volatile Pkt *)p)->arg = arg;
    ((volatile Pkt *)p)->arg2 = arg2;
    p->arg3 = arg3;
    p->mode = mode;
    strcpy(p->name, name);
    func_004363D8(p, (u8 *)p + size - 1);
    if (intr) {
        func_0043FBF0();
    }
    return 1;
}
#else
s32 func_001DC33C(S *s, Req *r, const char *name, s32 arg, s32 arg2, s32 arg3, s32 mode, u8 flag) {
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
    /* matching device: keep the selected mode in t4. */
    register u32 m asm("t4") = mode | 4;
    s16 *field = &p->mode;
    SetOp(&r->fl, 11);
    p->size = size;
    /* matching device: issue the three header stores in packet order. */
    ((volatile Pkt *)p)->cmd = 11;
    ((volatile Pkt *)p)->req = (s32)r;
    ((volatile Pkt *)p)->arg = arg;
    /* matching device: hold the sync byte in t6 while loading the handle. */
    register u32 sync asm("t6") = s->sync;
    s32 h = r->handle;
    p->handle = h;
    p->arg2 = arg2;
    p->arg3 = arg3;
    if (!sync) {
        m = mode;
        /* matching device: keep the unsynchronized path as a branch. */
        asm("" : "+r"(m));
    }
    /* matching device: use the separate halfword address after selecting the mode. */
    asm("" : "+r"(field) : "r"(m));
    *field = m;
    p->flag = flag != 0;
    strcpy(p->name, name);
    func_004363D8(p, (u8 *)p + size - 1);
    if (intr) {
        func_0043FBF0();
    }
    return 1;
}
#endif
