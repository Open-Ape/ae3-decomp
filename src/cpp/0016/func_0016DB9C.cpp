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
struct Manager {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual Record *create(const Key &);
};
struct Node { Node *next, *prev; Record *item; };
/* The iterator classes follow libstdc++'s std::list. */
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

extern "C" {
extern Manager *D_0063D568;
extern List D_0063D838;
/* matching device: the definition takes a loader and a name; this caller passes the record and its key. */
s32 func_0016D8EC(Record *, const Key &);
/* matching device: the definition takes the record as an integer. */
s32 func_0016DB1C(Record *);
}

extern "C" Record *func_0016DB9C(const Key &key)
{
    Record *result = 0;
    for (Iterator it = D_0063D838.begin(); it != D_0063D838.end(); it++) {
        Record *item = *it;
        if (item->is(key)) {
            result = item;
            break;
        }
    }
    if (!result) {
        result = D_0063D568->create(key);
        if (result) {
            if (func_0016D8EC(result, key) & 0x8000) {
                result->destroy();
                result = 0;
            } else {
                func_0016DB1C(result);
            }
        }
    }
    if (result)
        ++result->refs;
    return result;
}
