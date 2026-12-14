// Constructor of a pooled buffer (label string, pool, byte size, element stride and count, mode): allocates the
// element storage and its 12-byte entry table from the pool, then the data block and its 0x64-byte record.
// Retail keeps both constructor copies: the base-object one (C2) at 0x0024E894 and the complete-object one (C1)
// at 0x0024EA54.
// Needed for the match: the vector members are zeroed directly while their allocator temporary still gets its
// own stack slot (16 more bytes of frame); the entry fields are cleared y before x; the pool is used through
// the parameter, the counts through the members.
#include "common.h"
extern "C" {
extern char D_006EB1E0[];
void func_00627128(void *, const char *, void *) throw();
void func_00626FB0(void *, const void *) throw();
void func_0024E10C(void *, void *, s32, s32) throw();
}
struct Entry {
    s32 id, x, y;
};
struct Pool {
    virtual void *alloc(s32, const char *);
    s32 ref;
    void *get(s32 n)
    {
        ++ref;
        return alloc(n, D_006EB1E0);
    }
};
struct Text {
    char *p;
    Text(const char *s) throw()
    {
        char a;
        func_00627128(this, s, &a);
    }
    Text(const Text &o) throw() { func_00626FB0(this, &o); }
};
struct Alloc {
    Alloc() throw() {}
    Alloc(const Alloc &) throw() {}
    ~Alloc() throw() {}
};
static inline s32 *EmptyStorage(const Alloc &a = Alloc()) throw() { return 0; }
struct Record {
    Text name;
    s32 f4, f8;
    u8 padC[8];
    s32 f14, f18;
    u8 pad1C[0x44];
    s32 f60;
    Record(const Text &n) throw() : name(n), f4(0), f8(-1), f14(0), f18(0), f60(0) {}
};
struct B_0024E894 {
    Text name;
    Pool *pool;
    s32 size, stride, count, mode;
    s32 *begin, *end, *cap;
    s32 state;
    void *data, *storage;
    Record *rec;
    Entry *entries;
    B_0024E894(const char *label, Pool *p, s32 bytes, s32 step, s32 n, s32 kind);
};

B_0024E894::B_0024E894(const char *label, Pool *p, s32 bytes, s32 step, s32 n, s32 kind)
    : name(label), pool(p), size(bytes), stride(step), count(n), mode(kind), begin(EmptyStorage()), end(0), cap(0), data(0),
      storage(0), rec(0), entries(0)
{
    if (n > 0) {
        storage = p->get(step * n);
        entries = (Entry *)p->get(count * sizeof(Entry));
        for (s32 i = 0; i < count; i++) {
            Entry *e = entries + i;
            e->id = -1;
            e->y = 0;
            e->x = 0;
        }
    }
    if (size > 0) {
        data = p->get(size);
        rec = new Record(name);
        func_0024E10C(rec, data, 0, size);
        state = 0;
    } else {
        state = 3;
    }
}
