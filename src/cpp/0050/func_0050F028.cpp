// func_0050F028: find-or-create. Looks the key up (func_0050ED80) and returns the found entry's id; otherwise, if
// the source is valid, takes a free item from the pool at 0x24, fills it, builds a MotNodeStruct holding the names
// of the source's nodes, registers it (func_0025EE38) and adds the item (func_0050F65C).
#include "common.h"

typedef unsigned int size_t;
inline void *operator new(size_t, void *p) throw() { return p; }

struct Name { u128 a, b; };
struct Src;

extern "C" {
void *func_0041B800(size_t n) throw();
Name Octaword_fromText(const char *s) throw();
s32 func_003A7680(Src *s) throw();
s32 func_003A7860(Src *s) throw();
const char *func_003A7898(Src *s, u16 i) throw();
}

struct MotNodeStruct {
    s32 count;
    s32 cap;
    Name *data;
    s32 xC;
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
    Item(const Name &n, Src *s) : name(n), b20(1), b21(0), h22(0), src(s), w28(0), w2C(0), w30(0), w34(0) {}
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
Entry *func_0050ED80(Obj *self, const Name *key, Src *src) throw();
void *func_0036F1EC(void *pool) throw();
s32 func_0025EE38(s32 a, MotNodeStruct *m) throw();
s32 func_0050F65C(Obj *self, const Name *key, Item *it) throw();
}

extern "C" s32 func_0050F028(Obj *self, const Name *key, Src *src)
{
    Entry *e = func_0050ED80(self, key, src);
    if (e != 0)
        return e->id;
    if (func_003A7680(src) != 0)
        return -1;
    Item *it = new (func_0036F1EC(&self->pool)) Item(*key, src);
    MotNodeStruct *m = new MotNodeStruct;
    s32 n = func_003A7860(src);
    if (m->cap < n)
        m->reserve(n);
    m->count = n;
    for (s32 i = 0; i < n; i++) {
        Name *d = &m->data[i];
        *d = Octaword_fromText(func_003A7898(src, i));
    }
    it->w34 = func_0025EE38(self->x34, m);
    return func_0050F65C(self, key, it);
}
