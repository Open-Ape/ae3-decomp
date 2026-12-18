/* Field names are inferred from access offsets and use. */
/* matching device: -Os -G0 -fno-strict-aliasing for instruction order and register allocation. */
#include "common.h"
#include "mmi.h"

struct Name {
    s128 a, b;
    bool operator==(const Name &v) const {
        return EQ128(a, v.a) && EQ128(b, v.b);
    }
};
struct Node {
    Node *next, *prev;
    Name key;
    bool matches(const Name &v) const {
        return EQ128(key.a, v.a) && EQ128(key.b, v.b);
    }
};
struct Iterator {
    Node *p;
    Iterator(Node *n) : p(n) {}
    Iterator(const Iterator &i) : p(i.p) {}
    Iterator &operator++() { p = p->next; return *this; }
};
extern "C" void func_0044E6BC(s32, s32 *);

static inline Iterator erase(Iterator i)
{
    Node *p = i.p;
    Node *next = p->next;
    Node *prev = p->prev;
    prev->next = next;
    next->prev = prev;
    func_0044E6BC((s32)p, (s32 *)1);
    return Iterator(next);
}

extern "C" void func_0044E550(Node **self, const Name &key)
{
    Iterator i((*self)->next);
    Iterator end(*self);
    while (i.p != end.p) {
        Iterator next = i;
        ++next;
        if (i.p->matches(key))
            erase(i);
        i = next;
    }
}
