#include "common.h"

struct Str { char *p; };
struct String { char *p; } __attribute__((aligned(16)));
struct Alloc { char pad; } __attribute__((aligned(16)));
struct Rep { s32 len, cap, ref; };

struct Entry {
    Str s0;
    Str s4;
    s32 base;
    Str sC;
    Str s10;
    void *iop;
    void *x18;
    s32 x1C;
    Str s20;
    s32 pad24;
    s32 wait;
};

struct DIter {
    Entry **cur, **first, **last, ***node;
    DIter() {}
    DIter(const DIter &x) : cur(x.cur), first(x.first), last(x.last), node(x.node) {}
    DIter(Entry **c, Entry **f, Entry **l, Entry ***n) : cur(c), first(f), last(l), node(n) {}
};
struct BdIter;
extern "C" void func_0024DA28(BdIter *) throw();
extern "C" void func_0024DAC0(BdIter *) throw();
struct BdIter { s32 pad; BdIter() { func_0024DA28(this); } ~BdIter() { func_0024DAC0(this); } };

extern "C" {
s32 func_0036A340(s32, const char *) throw();
s32 func_00255B34(void) throw();
s32 func_00252E1C(void) throw();
s32 func_00252C18(s32) throw();
s32 func_00252B3C(s32, const char *, s32, s32) throw();
s32 func_00252B8C(s32, const char *) throw();
s32 func_00252BC4(s32, BdIter *, const char *, const char *) throw();
void func_0024DA28(BdIter *) throw();
void func_0024DAC0(BdIter *) throw();
void *func_0024DC84(BdIter *, const char *) throw();
s32 func_0024DC9C(BdIter *, const char *) throw();
void func_00626FB0(void *, void *) throw();
void func_00627600(void *, const char *, s32) throw();
void *func_00627718(void *, void *) throw();
void func_0049BF08(void *, void *, void *) throw();
void func_00626D48(Rep *, Alloc *) throw();
void func_00626C70(Alloc *) throw();
void func_00626C68(void *) throw();
void func_006271F8(void *) throw();
void func_0049C148(void *) throw();
void func_0041A3B0(void *) throw();
s32 strlen(const char *) throw();
DIter *func_005B9498(DIter *) throw();
void func_005B8ECC(void *) throw();
void *sceSifAllocIopHeap(s32) throw();
void *func_0041B800(s32) throw();
s32 func_00361AD4(void *) throw();
s32 func_0035FE34(void *) throw();
s32 func_00360040(void *, s32, void *, s32) throw();
s32 func_003F6440(void *, s32, s32) throw();
int func_003F64B8(s32) throw();
s32 sceSifFreeIopHeap(void *) throw();
extern void *D_006B3EB0 __attribute__((weak));
extern s32 D_00697F10;
extern s32 D_006981D8;
extern char D_0072BFB4;
extern char D_00715160[];
extern char D_00715168[];
extern char D_00715170[];
extern char D_00715178[];
extern char D_00715180[];
}

struct Mgr {
    Entry ***map;
    s32 map_size;
    DIter start;
    DIter finish;

    s32 state;
    s32 pad2C;
    s32 cnt;
    DIter end() { return DIter(finish.cur, finish.first, finish.last, finish.node); }
};

struct Loader {
    Mgr *mgr;
    s32 off;
    s32 src;
    s32 remain;
    s32 pos;
    s32 sub;
    s32 chunk;
    s32 handle;
    s32 count;
};

static inline u32 buf_size() { return 128; }
static inline s32 diff(const DIter &x, const DIter &y)
{
    return (s32)buf_size() * (x.node - y.node - 1) + (x.cur - x.first) + (y.last - y.cur);
}

static inline Entry *back(Mgr *m)
{
    DIter tmp = m->end();
    func_005B9498(&tmp);
    return *tmp.cur;
}

static inline const char *c_str(Str *s)
{
    s32 n = ((Rep *)s->p - 1)->len;
    s->p[n] = D_0072BFB4;
    return s->p;
}

static inline void destroy(void *s, Alloc *a)
{
    func_00626D48((Rep *)((Str *)s)->p - 1, a);
    func_00626C70(a);
    func_00626C68(s);
}

extern "C" void func_00369964(Loader *self)
{
    func_0036A340(D_006981D8, D_00715160);
    func_0036A340(D_006981D8, D_00715168);
    switch (self->mgr->state) {
    case 0:
        if (diff(self->mgr->finish, self->mgr->start) != 0) {
            self->mgr->state = 1;
        }
        break;
    case 1: {
        DIter it = self->mgr->end();
        if (it.cur == it.first) {
            it.node = it.node - 1;
            it.first = *it.node;
            it.last = it.first + 128;
            it.cur = it.last;
        }
        --it.cur;
        Entry *e = *it.cur;
        if (--e->wait >= 0) {
            break;
        }
        String s10;
        String s20;
        String s30;
        String s40;
        Alloc a;
        Str *bd = &e->sC;
        func_00255B34();
        s32 r = func_00252E1C();
        func_00626FB0(&s10, &e->s20);
        func_00626FB0(&s20, &s10);
        func_00627600(&s20, D_00715170, strlen(D_00715170));
        func_00627718(&e->s10, &s10);
        func_0049BF08(&s40, &s20, &e->s0);
        func_00626FB0(&s30, &s40);
        func_00627600(&s30, D_00715178, strlen(D_00715178));
        func_00627718(bd, &s30);
        destroy(&s30, &a);
        destroy(&s40, &a);
        if (func_00252B3C(r, c_str(&e->sC), func_00252C18(r), 1) == 0) {
            self->mgr->state = 2;
        } else {
            self->mgr->state = 3;
        }
        destroy(&s20, &a);
        destroy(&s10, &a);
        break;
    }
    case 2: {
        Entry *e = back(self->mgr);
        s32 r = func_00252E1C();
        s32 v = func_00252C18(r);
        if (func_00252B3C(r, c_str(&e->sC), v, 1) != 0) {
            self->mgr->state = 3;
        }
        break;
    }
    case 3: {
        Entry *e = back(self->mgr);
        s32 r = func_00252E1C();
        BdIter bi;
        func_00252BC4(r, &bi, c_str(&e->s10), D_00715180);
        e->x18 = func_0024DC84(&bi, c_str(&e->s0));
        e->x1C = func_0024DC9C(&bi, c_str(&e->s0));
        self->mgr->state = 4;
        break;
    }
    case 4: {
        Entry *e = back(self->mgr);
        void *v = sceSifAllocIopHeap(0x10000);
        self->src = (s32)e->x18;
        self->off = 0;
        self->remain = e->x1C;
        e->iop = v;
        self->pos = 0;
        self->sub = 0;
        self->count = 0;
        self->mgr->state = 6;
        break;
    }
    case 5: {
        if (++self->mgr->cnt != 1) {
            break;
        }
        {
            Entry *e = back(self->mgr);
            s32 r = func_00252E1C();
            func_00252B8C(r, c_str(&e->sC));
        }
        Entry *e = back(self->mgr);
        if (e != 0) {
            Alloc a;
            func_006271F8(&e->s20);
            func_006271F8(&e->s10);
            func_006271F8(&e->sC);
            func_006271F8(&e->s4);
            func_00626D48((Rep *)e->s0.p - 1, &a);
            func_00626C70(&a);
            func_0049C148(e);
            func_0041A3B0(e);
        }
        {
            Mgr *m = self->mgr;
            if (m->finish.cur != m->finish.first) {
                --m->finish.cur;
            } else {
                func_005B8ECC(m);
            }
        }
        self->mgr->state = 0;
        break;
    }
    case 6: {
        Entry *e = back(self->mgr);
        switch (self->sub) {
        case 0: {
            s32 n;
            if (D_006B3EB0 == 0) {
                void *p = func_0041B800(0x34);
                func_00361AD4(p);
                D_006B3EB0 = p;
            }
            if (D_00697F10 == 0) {
                func_0035FE34(D_006B3EB0);
            }
            func_00360040(D_006B3EB0, self->src, e->iop, 0x10000);
            n = self->remain;
            if (n > 0x10000) {
                n = 0x10000;
            }
            self->chunk = n;
            self->handle = func_003F6440(e->iop, e->base + self->off, n);
            self->sub = 1;
            break;
        }
        case 1:
            self->count++;
            if (func_003F64B8(self->handle) == 0) {
                self->sub = 2;
            }
            break;
        case 2:
            self->src += self->chunk;
            self->off += self->chunk;
            self->remain -= self->chunk;
            self->pos += self->chunk;
            if (self->remain > 0) {
                self->sub = 0;
            } else {
                sceSifFreeIopHeap(e->iop);
                self->mgr->state = 5;
                self->mgr->cnt = 0;
            }
            break;
        }
        break;
    }
    }
}
