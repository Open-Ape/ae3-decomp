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

extern const Pair D_006DDAA0;
extern char D_006DDAA8[], D_006AD8D8[];
void func_0025B550(void *);
void func_0028E6A4(void *);
void func_001F792C(void *);
void func_00256CD0(void *);

void func_001FE42C(u8 *self)
{
    func_0025B550(self);
    *(void **)self = D_006AD8D8;
    func_0028E6A4(self + 0xDA8);
    func_001F792C(self + 0x12C0);
    *(s32 *)(self + 0x12DC) = 0;
    func_00256CD0(self + 0x12E4);
    func_00256CD0(self + 0x1300);
    s32 *p = (s32 *)(self + 0x131C);
    s32 i = 30;
    do { *p++ = 0; } while (--i != -1);
    p = (s32 *)(self + 0x1398);
    i = 30;
    do { *p++ = 0; } while (--i != -1);
    func_001F792C(self + 0x1530);
    create(self, (s32)D_006DDAA8, D_006DDAA0, 16);
}
