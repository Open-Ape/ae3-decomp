#include "common.h"

struct Item { u8 pad[16]; int id; };
struct NodeBase {
    NodeBase *next;
    NodeBase *prev;
};
struct Node : NodeBase {
    Item *data;
};

extern "C" void _ZdlPv(void *);

struct IterBase {
    NodeBase *node;
    IterBase() {}
    IterBase(NodeBase *n) : node(n) {}
    void incr() { node = node->next; }
    bool operator!=(const IterBase &x) const { return node != x.node; }
};

struct Iter : IterBase {
    Iter() {}
    Iter(NodeBase *n) : IterBase(n) {}
    Iter(const Iter &x) : IterBase(x.node) {}
    Item *&operator*() const { return ((Node *)node)->data; }
    Iter operator++(int) { Iter prev = *this; incr(); return prev; }
    Iter &operator++() { incr(); return *this; }
};

struct List {
    Node *head;
    Iter begin() { return Iter(head->next); }
    Iter end() { return Iter(head); }
};

extern "C" s32 **func_0057F55C(s32 **, s32, s32 **);
extern "C" void func_0057F438(List *list, int id)
{
    Iter it = list->begin();
    while (it != list->end()) {
        if ((*it)->id == id) {
            _ZdlPv(*it);
            Iter next;
            Iter copy = it;
            func_0057F55C((s32 **)&next, (s32)list, (s32 **)&copy);
            it = next;
        } else {
            it++;
        }
    }
}
