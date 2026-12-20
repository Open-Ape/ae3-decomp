#include "common.h"

/* Inferred list layout, with a 16-byte aligned value following the two links. */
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
    void advance() { node = node->next; }
    bool operator!=(const IteratorBase &other) const { return node != other.node; }
};

template <class T>
struct Iterator : IteratorBase {
    typedef Iterator<T> iterator;
    typedef Iterator<T> Self;
    typedef Node<T> NodeType;
    Iterator(NodeType *other) : IteratorBase(other) {}
    Iterator(const iterator &other) : IteratorBase(other.node) {}
    T &operator*() const { return ((NodeType *)node)->data; }
    Self operator++(int) { Self tmp = *this; this->advance(); return tmp; }
};
extern "C" void func_0053D5C4(void *, s32);

template <class T>
struct List {
    typedef Node<T> NodeType;
    typedef Iterator<T> iterator;
    NodeType *node;
    iterator begin() { return (NodeType *)(node->next); }
    iterator end() { return node; }
    static NodeBase *erase(iterator pos) {
        NodeBase *cur = pos.node;
        NodeBase *next = cur->next;
        NodeBase *prev = cur->prev;
        prev->next = next;
        next->prev = prev;
        func_0053D5C4(cur, 1);
        return next;
    }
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

struct Item_002A8E94 {
    Name name;
};
struct Mgr_002A8E94 {
    List<Item_002A8E94> items;
};
struct Owner_002A8E94 {
    Mgr_002A8E94 *mgr;
};

/* matching device: -fforce-addr keeps the node and search key addresses separate. */
extern "C" void func_002A8870(Item_002A8E94 *);
extern "C" void func_002A8E94(Owner_002A8E94 *self, const Name &name)
{
    /* matching device: keep the list owner in t3 during the search. */
    register Mgr_002A8E94 *m asm("t3") = self->mgr;
    List<Item_002A8E94>::iterator it = m->items.begin();
    Iterator<Item_002A8E94> last = m->items.end();
    while (it != last) {
        Item_002A8E94 *p = &*it;
        if (p->name == name) {
            func_002A8870(p);
            /* matching device: reuse the end iterator slot for the returned successor. */
            last.node = List<Item_002A8E94>::erase(it);
            return;
        }
        it++;
        last.node = m->items.node;
    }
}
