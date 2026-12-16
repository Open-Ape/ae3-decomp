#include "common.h"

typedef struct {
    s32 a;
    s32 b;
} Pair;

typedef struct {
    u8 pad[0x284];
    Pair p;
    void *owner;
} EntryView;

typedef struct {
    u8 pad0[0x40];
    s32 idx;
    s32 sub[8];
    s32 a[8][8];
    s32 b[8][8];
    s32 state[8];
} Obj;

void *_Znwj(s32);
void func_0025AD04(void *);
void func_0025B1BC(void *, s32);
void func_0025B9F4(void *, void *, s32);

static inline Obj *create(void *a0, s32 a1, Pair a2, s32 a3) {
    Obj *p = _Znwj(0x330);
    func_0025AD04(p);
    if (p != 0) {
        Pair tmp = a2;
        s32 i = p->idx;
        EntryView *e = (EntryView *)((u8 *)p + i * 16);
        p->state[i] = 2;
        e->owner = a0;
        p->a[i][p->sub[i]] = 0;
        p->b[i][p->sub[i]] = 0;
        e->p.a = tmp.a;
        e->p.b = tmp.b;
        func_0025B1BC(p, a1);
        func_0025B9F4(a0, p, a3);
    }
    return p;
}

extern const Pair D_00702C18;
extern char D_00702C20[], D_006B09C8[];
void func_0025B550(void *);
void func_0028E6A4(void *);
void func_00256CD0(void *);
void func_002573CC(void *);

void func_002FA004(u8 *self)
{
    func_0025B550(self);
    *(void **)self = D_006B09C8;
    func_0028E6A4(self + 0x238);
    *(s32 *)(self + 0x760) = 0;
    func_002573CC(self + 0x770);
    u8 *p = self + 0x830;
    s32 i = 2;
    do {
        func_00256CD0(p);
        p += 0x1C;
    } while (--i != -1);
    s32 *row = (s32 *)(self + 0x884);
    s32 outer = 2;
    do {
        s32 *ptr = row;
        s32 inner = 2;
        do {
            *ptr++ = 0;
        } while (--inner != -1);
        row += 3;
    } while (--outer != -1);
    create(self, (s32)D_00702C20, D_00702C18, 16);
}
