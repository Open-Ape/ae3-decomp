/* matching device: -fno-regmove keeps the packet fields in separate registers. */
#include "common.h"

/* Request and packet layouts inferred from the header and payload stores. */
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
#ifdef VERSION_SCPS_15096
    s32 arg2;
    s32 mode;
#else
    s16 arg2;
    s16 mode;
    s32 arg3;
    s32 arg4;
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

/* The Japanese version has the older packet: arg2 and mode are 32-bit words, arg3 and arg4 do not exist, and the
   name starts at 0x1C. */
#ifdef VERSION_SCPS_15096
s32 func_001DBD6C(S *s, Req *r, const char *name, s32 arg, s32 arg2, s32 mode) {
    u32 size = (strlen(name) + 0x2C) & ~0xF;
    s32 intr = DIntr();
    Pkt *p = (Pkt *)func_001DB9A4(s, size);
    if (p == 0) {
        if (intr) {
            func_0043FBF0();
        }
        return 0;
    }
    func_004C594C(r);
    SetOp(&r->fl, 3);
    p->size = size;
    p->cmd = 3;
    p->req = (s32)r;
    if (s->sync) {
        mode |= 4;
    }
    p->handle = r->handle;
    p->arg = arg;
    p->arg2 = arg2;
    p->mode = mode;
    strcpy(p->name, name);
    func_004363D8(p, (u8 *)p + size - 1);
    if (intr) {
        func_0043FBF0();
    }
    return 1;
}
#else
s32 func_001DBD6C(S *s, Req *r, const char *name, s32 arg, s32 arg2, s32 arg3, s32 arg4, s32 mode) {
    u32 size = (strlen(name) + 0x30) & ~0xF;
    /* matching device: retain the register for intr. */
    register s32 intr asm("s5") = DIntr();
    Pkt *p = (Pkt *)func_001DB9A4(s, size);
    if (p == 0) {
        if (intr) {
            func_0043FBF0();
        }
        return 0;
    }
    func_004C594C(r);
    /* matching device: build the mode in t4 and separate the synchronization paths. */
    register u32 m asm("t4") = mode | 4;
    /* matching device: keep the halfword address in t5 across the branch. */
    register s16 *field asm("t5") = &p->mode;
    SetOp(&r->fl, 3);
    p->size = size;
    /* matching device: preserve the packet header store order. */
    ((volatile Pkt *)p)->cmd = 3;
    ((volatile Pkt *)p)->req = (s32)r;
    ((volatile Pkt *)p)->arg2 = arg2;
    s32 h = r->handle;
    /* matching device: hold the sync byte in t6 while writing the handle. */
    register u32 sync asm("t6") = s->sync;
    ((volatile Pkt *)p)->handle = h;
    ((volatile Pkt *)p)->arg = arg;
    if (!sync) {
        m = mode;
        /* matching device: retain the branch before writing the field. */
        asm("" : "+r"(m) : "r"(field));
    }
    /* matching device: keep the handle live until the mode address is used. */
    asm("" : "+r"(field) : "r"(h));
    *field = m;
    p->arg3 = arg3;
    p->arg4 = arg4;
    strcpy(p->name, name);
    func_004363D8(p, (u8 *)p + size - 1);
    if (intr) {
        func_0043FBF0();
    }
    return 1;
}
#endif
