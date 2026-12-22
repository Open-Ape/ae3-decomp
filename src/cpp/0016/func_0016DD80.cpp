// func_0016DD80: finds the record with the given two-part name in the global std::list at D_0063D838.
// Returns 0 when no record has that name.
#include "common.h"

typedef int Words __attribute__((vector_size(16)));
typedef short Halves __attribute__((vector_size(16)));

static inline s32 equal(u128 a, u128 b)
{
    Words mask = __builtin_mips5900_pceqw((Words)a, (Words)b);
    Halves packed = __builtin_mips5900_ppach((Halves)(u128)0, (Halves)mask);
    u128 full = (u128)packed;
    u64 bits = full;
    s32 result;
    u64 n = ~bits;
    /* matching device: reduce the packed comparison to a single flag. */
    __asm__("sltiu %0,%1,1" : "=r"(result) : "r"(n));
    return result;
}

struct Key {
    u128 a, b;
};
struct Record {
    virtual void slot0();
    virtual void destroy();
    u8 pad[12];
    Key key;
    s32 refs;
    int is(const Key &k) const { return equal(key.a, k.a) && equal(key.b, k.b); }
};
struct Node { Node *next, *prev; Record *item; };
/* The iterator classes follow the std::list of libstdc++. */
struct IteratorBase {
    Node *node;
    IteratorBase(Node *n) : node(n) {}
    IteratorBase() {}
    void advance() { node = node->next; }
    bool operator!=(const IteratorBase &o) const { return node != o.node; }
};
struct Iterator : IteratorBase {
    Iterator(Node *n) : IteratorBase(n) {}
    Iterator() {}
    Iterator(const Iterator &o) : IteratorBase(o.node) {}
    Record *&operator*() const { return node->item; }
    Iterator &operator++() { advance(); return *this; }
    Iterator operator++(int) { Iterator old = *this; advance(); return old; }
};
struct List {
    Node *node;
    Iterator begin() { return node->next; }
    Iterator end() { return node; }
};

extern "C" List D_0063D838;

extern "C" Record *func_0016DD80(const Key &key)
{
    for (Iterator it = D_0063D838.begin(); it != D_0063D838.end(); it++) {
        Record *item = *it;
        if (item->is(key))
            return item;
    }
    return 0;
}
