#include "common.h"

struct NodeBase {
    NodeBase *next;
    NodeBase *prev;
};
template <class T>
struct Node : NodeBase {
    T data;
};
struct IteratorBase {
    NodeBase *node;
    IteratorBase(NodeBase *other) : node(other) {}
    IteratorBase() {}
    void advance() { node = node->next; }
    bool operator!=(const IteratorBase &other) const { return node != other.node; }
};
template <class T>
struct Iterator : IteratorBase {
    typedef Iterator<T> iterator;
    typedef Iterator<T> Self;
    typedef Node<T> NodeType;
    Iterator(NodeType *other) : IteratorBase(other) {}
    Iterator() {}
    Iterator(const iterator &other) : IteratorBase(other.node) {}
    T &operator*() const { return ((NodeType *)node)->data; }
    Self operator++(int) { Self tmp = *this; this->advance(); return tmp; }
};
template <class T>
struct List {
    typedef Node<T> NodeType;
    typedef Iterator<T> iterator;
    NodeType *node;
    iterator begin() { return (NodeType *)(node->next); }
    iterator end() { return node; }
};

typedef int v4si __attribute__((vector_size(16)));

/* matching device: pack and reduce the 128-bit equality result. */
static inline s32 Eq128(u128 a, u128 b)
{
    v4si t = __builtin_mips5900_pceqw((v4si)a, (v4si)b);
    s32 r;
    __asm__("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(r) : "r"(t));
    return r;
}

struct Name {
    u128 a, b;
};

static inline bool operator==(const Name &x, const Name &y)
{
    return Eq128(x.a, y.a) && Eq128(x.b, y.b);
}

struct Item_002A8F60 {
    Name name;
};
struct Mgr_002A8F60 {
    List<Item_002A8F60> items;
};
struct Owner_002A8F60 {
    Mgr_002A8F60 *mgr;
};

/* matching device: -fforce-addr keeps the node and search key addresses separate. */
extern "C" Item_002A8F60 *func_002A8F60(Owner_002A8F60 *self, const Name &name)
{
    Mgr_002A8F60 *m = self->mgr;
    List<Item_002A8F60>::iterator it;
    for (it = m->items.begin(); it != m->items.end(); it++) {
        Item_002A8F60 *p = &*it;
        if (p->name == name)
            return p;
        /* matching device: reload the end sentinel after advancing. */
        __asm__ volatile("" : "+r"(m));
    }
    return 0;
}
