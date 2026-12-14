// func_004E3D10: L_004E3D10::remove(value), std::list<Item *>::remove as in libstdc++ v3 (erase and func_004E3F20, the
// node deallocation, inlined; iterators with a user copy constructor live in memory).
#include "common.h"

struct Item;
struct NodeBase {
    NodeBase *next;
    NodeBase *prev;
};
struct Node : NodeBase {
    Item *data;
};

extern "C" void func_004E3F20(Node *p, s32 n);

struct IterBase {
    NodeBase *node;
    IterBase(NodeBase *n) : node(n) {}
    void incr() { node = node->next; }
    bool operator!=(const IterBase &x) const { return node != x.node; }
};

struct Iter : IterBase {
    Iter(NodeBase *n) : IterBase(n) {}
    Iter(const Iter &x) : IterBase(x.node) {}
    Item *&operator*() const { return ((Node *)node)->data; }
    Iter &operator++() { incr(); return *this; }
};

struct L_004E3D10 {
    Node *head;
    Iter begin() { return Iter(head->next); }
    Iter end() { return Iter(head); }
    void put_node(Node *p) { func_004E3F20(p, 1); }
    Iter erase(Iter pos)
    {
        NodeBase *next = pos.node->next;
        NodeBase *prev = pos.node->prev;
        Node *n = (Node *)pos.node;
        prev->next = next;
        next->prev = prev;
        put_node(n);
        return Iter(next);
    }
    void remove(Item *const &value);
};

void L_004E3D10::remove(Item *const &value)
{
    Iter first = begin();
    Iter last = end();
    while (first != last) {
        Iter next = first;
        ++next;
        if (*first == value) erase(first);
        first = next;
    }
}
