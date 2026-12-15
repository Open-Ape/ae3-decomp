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

struct Key_0049E7A4 {
    u8 pad0[0x10];
    Name name;
};

struct Entry_0049E7A4 {
    s32 pad0;
    Key_0049E7A4 *key;
};

static inline s32 Match(const Entry_0049E7A4 *e, const Name &k)
{
    return Eq128(e->key->name.a, k.a) && Eq128(e->key->name.b, k.b);
}

struct Node_0049E7A4 {
    Node_0049E7A4 *next;
    Node_0049E7A4 *prev;
    Entry_0049E7A4 *data;
};

struct It_0049E7A4 {
    Node_0049E7A4 *node;
    It_0049E7A4(Node_0049E7A4 *n) : node(n) {}
    It_0049E7A4(const It_0049E7A4 &o) : node(o.node) {}
    bool operator!=(const It_0049E7A4 &o) const { return node != o.node; }
    It_0049E7A4 operator++(int) { It_0049E7A4 t = *this; node = node->next; return t; }
    Entry_0049E7A4 *&operator*() const { return node->data; }
};

struct List_0049E7A4 {
    Node_0049E7A4 *head;
    It_0049E7A4 begin() { return It_0049E7A4(head->next); }
    It_0049E7A4 end() { return It_0049E7A4(head); }
};

extern "C" Entry_0049E7A4 *func_0049E7A4(List_0049E7A4 *list, const Name &key)
{
    for (It_0049E7A4 it = list->begin(); it != list->end(); it++) {
        if (Match(*it, key)) {
            return *it;
        }
    }
    return 0;
}
