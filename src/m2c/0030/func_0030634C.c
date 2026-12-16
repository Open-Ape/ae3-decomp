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

extern const Pair D_00703F98;
extern char D_00703FA0[], D_006B0AD0[];
void func_0025B550(void *);
void func_0028E6A4(void *);
void func_00256CD0(void *);

void func_0030634C(u8 *self)
{
    func_0025B550(self);
    *(void **)self = D_006B0AD0;
    func_0028E6A4(self + 0x23C);
    u8 *p = self + 0x744;
    /* matching device: keep the loop counter in the shared saved register. */
    register s32 i asm("s1") = 1;
    __asm__("" : "+r"(i));
    do {
        func_0028E6A4(p);
        p += 0x508;
    } while (--i != -1);
    p = self + 0x1154;
    i = 1;
    do {
        func_0028E6A4(p);
        p += 0x508;
    } while (--i != -1);
    p = self + 0x1B90;
    i = 1;
    do {
        func_00256CD0(p);
        p += 0x1C;
    } while (--i != -1);
    s32 *row = (s32 *)(self + 0x1C08);
    s32 outer = 1;
    do {
        s32 *ptr = row;
        s32 inner = 1;
        do {
            *ptr++ = 0;
        } while (--inner != -1);
        row += 2;
    } while (--outer != -1);
    create(self, (s32)D_00703FA0, D_00703F98, 16);
}
