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

void *func_0041B800(s32);
void func_0025AD04(void *);
void func_0025B1BC(void *, s32);
void func_0025B9F4(void *, void *, s32);

static inline Obj *create(void *a0, s32 a1, Pair a2, s32 a3) {
    Obj *p = func_0041B800(0x330);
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

extern const Pair D_006DCAC0;
extern char D_006DCAC8[], D_006AD8A8[];
void func_0025B550(void *);
void func_0028E6A4(void *);
void func_001F792C(void *);
void func_00256CD0(void *);
void func_00257C78(void *);

void func_001F30F0(u8 *self)
{
    /* matching device: keep the member loop index across calls */
    register s32 i asm("s2");
    u8 *p;
    func_0025B550(self);
    *(void **)self = D_006AD8A8;
    *(s32 *)(self + 0x238) = 0;
    func_0028E6A4(self + 0x23C);
    func_00256CD0(self + 0x758);
    func_001F792C(self + 0x7D8);
    func_00256CD0(self + 0x7F4);
    p = self + 0x810;
    i = 1;
    asm("" : "+r"(i));
    do {
        func_00256CD0(p);
        p += 0x1C;
    } while (--i != -1);
    *(s32 *)(self + 0x8A0) = 0;
    *(s32 *)(self + 0x8A4) = 0;
    *(s32 *)(self + 0x8A8) = 0;
    create(self, (s32)D_006DCAC8, D_006DCAC0, 16);
}
