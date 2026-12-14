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

extern Pair D_006DD640;
extern char D_006DD648[], D_006AD8C8[];
void func_0025B550(void *);
void func_0028E6A4(void *);
void func_001F792C(void *);
void func_00256CD0(void *);
void func_00257C78(void *);

void func_001FBD34(u8 *self)
{
    func_0025B550(self);
    *(void **)self = D_006AD8C8;
    func_0028E6A4(self + 0x23C);
    func_001F792C(self + 0x744);
    func_00257C78(self + 0x770);
    func_00256CD0(self + 0x814);
    *(void **)(self + 0x858) = 0;
    create(self, (s32)D_006DD648, D_006DD640, 16);
}
