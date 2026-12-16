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

extern const Pair D_007045F0;
extern char D_007045F8[], D_006B0B00[];
void func_0025B550(void *);
void func_0028E6A4(void *);

void func_003096CC(u8 *self)
{
    func_0025B550(self);
    *(void **)self = D_006B0B00;
    func_0028E6A4(self + 0x238);
    s16 *first = (s16 *)(self + 0x770);
    s32 count = 1;
    do {
        s16 *q = first;
        s32 j = 1;
        do {
            q[0] = -1;
            q[1] = -1;
            q += 2;
        } while (--j != -1);
        first += 4;
    } while (--count != -1);
    *(s32 *)(self + 0x7A0) = 0;
    s32 *row = (s32 *)(self + 0x7A4);
    s32 outer = 1;
    do {
        s32 *ptr = row;
        s32 inner = 1;
        do {
            *ptr++ = 0;
        } while (--inner != -1);
        row += 2;
    } while (--outer != -1);
    s32 i, j;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 2; j++) {
            *(s32 *)(self + (i * 2 + j) * 4 + 0x740) = 0;
        }
    }
    create(self, (s32)D_007045F8, D_007045F0, 16);
}
