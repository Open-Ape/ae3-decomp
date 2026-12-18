#include "common.h"

/* The item and node list share their layout with func_0050F028. */
typedef unsigned int size_t;
/* matching device: construct the item in the pool slot. */
inline void *operator new(size_t, void *p) throw() { return p; }

struct Name { u128 a, b; };
struct Src;

extern "C" {
void *func_0041B800(size_t n) throw();
s32 func_002658D4(s32 s) throw();
/* The wrapper forwards the node index to func_00263154 and returns its record pointer. */
const Name *func_00265918(s32 s, s32 i) throw();
}

struct MotNodeStruct {
    s32 count;
    s32 cap;
    Name *data;
    s32 xC;
    /* matching device: use the same allocator as the adjacent node list constructor. */
    static void *operator new(size_t n) { return func_0041B800(n); }
    MotNodeStruct() : count(0), cap(0), data(0), xC(0) {}
    void reserve(int n);
};

struct Item {
    Name name;
    u8 b20;
    u8 b21;
    u16 h22;
    Src *src;
    s32 w28;
    s32 w2C;
    s32 w30;
    s32 w34;
    Item(const Name &n, s32 s) : name(n), b20(1), b21(1), h22(s), src(0), w28(0), w2C(0), w30(0), w34(0) {}
};

struct Entry { s32 id; };
struct Pool;
struct Obj {
    u8 pad0[0x24];
    Pool *pool;
    u8 pad28[0xC];
    s32 x34;
};

extern "C" {
Entry *func_0050ED80(Obj *self, const Name *key) throw();
void *func_0036F1EC(void *pool) throw();
s32 func_0025EE38(s32 a, MotNodeStruct *m) throw();
s32 func_0050F65C(Obj *self, const Name *key, Item *it) throw();
}

extern "C" s32 func_0050F1B4(Obj *self, const Name *key, s32 src)
{
    Entry *e = func_0050ED80(self, key);
    if (e != 0)
        return e->id;
    Item *it = new (func_0036F1EC(&self->pool)) Item(*key, src);
    MotNodeStruct *m = new MotNodeStruct;
    s32 n = func_002658D4(src);
    if (m->cap < n)
        m->reserve(n);
    m->count = n;
    for (s32 i = 0; i < n; i++) {
        Name *d = &m->data[i];
        *d = *func_00265918(src, i);
    }
    it->w34 = func_0025EE38(self->x34, m);
    return func_0050F65C(self, key, it);
}
