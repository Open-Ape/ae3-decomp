// func_0010C624: calls func_0010C948 with every item of the list behind D_00630278 (std::list-like: node base type distinct
// from the node type, iterator with a user copy constructor, post-increment).
#include "common.h"

struct Item;
struct NodeBase {
    NodeBase *next;
    NodeBase *prev;
};
struct Node : NodeBase {
    Item *value;
};

struct IterBase {
    NodeBase *node;
    IterBase(NodeBase *n) : node(n) {}
    void incr() { node = node->next; }
    bool operator!=(const IterBase &x) const { return node != x.node; }
};

struct Iter : IterBase {
    Iter(Node *n) : IterBase(n) {}
    Iter(const Iter &x) : IterBase(x.node) {}
    Item *&operator*() const { return ((Node *)node)->value; }
    Iter operator++(int) { Iter tmp = *this; incr(); return tmp; }
    Iter &operator++() { incr(); return *this; }
};

struct List {
    Node *head;
    Iter begin() { return Iter((Node *)head->next); }
    Iter end() { return Iter(head); }
};

extern List *D_00630278;
extern "C" void func_0010C948(Item *);

extern "C" void func_0010C624(void)
{
    for (Iter it = D_00630278->begin(); it != D_00630278->end(); it++) {
        func_0010C948(*it);
    }
}
