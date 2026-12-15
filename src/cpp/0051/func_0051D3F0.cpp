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

struct Entry_0051D3F0 {
    Name name;
};

static inline bool Match(const Entry_0051D3F0 *e, const Name &k)
{
    return Eq128(e->name.a, k.a) && Eq128(e->name.b, k.b);
}

struct Node_0051D3F0 {
    Node_0051D3F0 *next;
    Node_0051D3F0 *prev;
    Entry_0051D3F0 *data;
};

struct It_0051D3F0 {
    Node_0051D3F0 *node;
    It_0051D3F0(Node_0051D3F0 *n) : node(n) {}
    It_0051D3F0(const It_0051D3F0 &o) : node(o.node) {}
    bool operator!=(const It_0051D3F0 &o) const { return node != o.node; }
    It_0051D3F0 operator++(int) { It_0051D3F0 t = *this; node = node->next; return t; }
    Entry_0051D3F0 *&operator*() const { return node->data; }
};

struct List_0051D3F0 {
    Node_0051D3F0 *head;
    It_0051D3F0 begin() { return It_0051D3F0(head->next); }
    It_0051D3F0 end() { return It_0051D3F0(head); }
};

extern "C" Entry_0051D3F0 *func_0051D3F0(List_0051D3F0 *list, const Name &key)
{
    for (It_0051D3F0 it = list->begin(); it != list->end(); it++) {
        if (Match(*it, key)) {
            return *it;
        }
    }
    return 0;
}
