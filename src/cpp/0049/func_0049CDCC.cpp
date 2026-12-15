#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

static inline s32 Eq128(v4si a, v4si b)
{
    v4si t = __builtin_mips5900_pceqw(a, b);
    s32 r;
    /* matching device: pceqw result reduction */
    __asm__("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(r) : "r"(t));
    return r;
}

struct Name {
    v4si a, b;
    s32 operator==(const Name &o) const { return Eq128(o.a, a) && Eq128(o.b, b); }
};

struct Entry_0049CDCC {
    u8 pad0[0x10];
    Name name;
};

static inline s32 Match(const Entry_0049CDCC *e, const Name &k)
{
    return Eq128(e->name.a, k.a) && Eq128(e->name.b, k.b);
}

struct Node_0049CDCC {
    Node_0049CDCC *next;
    Node_0049CDCC *prev;
    Entry_0049CDCC *data;
};

struct It_0049CDCC {
    Node_0049CDCC *node;
    It_0049CDCC(Node_0049CDCC *n) : node(n) {}
    bool operator!=(const It_0049CDCC &o) const { return node != o.node; }
    It_0049CDCC &operator++() { node = node->next; return *this; }
    Entry_0049CDCC *&operator*() const { return node->data; }
};

struct List_0049CDCC {
    Node_0049CDCC *head;
    It_0049CDCC begin() { return It_0049CDCC(head->next); }
    It_0049CDCC end() { return It_0049CDCC(head); }
};

extern "C" Entry_0049CDCC *func_0049CDCC(List_0049CDCC *list, const Name &key)
{
    for (It_0049CDCC it = list->begin(); it != list->end(); ++it) {
        if (Match(*it, key)) {
            return *it;
        }
    }
    return 0;
}
