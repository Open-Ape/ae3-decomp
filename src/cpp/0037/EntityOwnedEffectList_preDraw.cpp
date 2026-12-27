// EntityOwnedEffectList_preDraw: for every item of the owner's list (std::list-like: node base type distinct from the node type,
// iterator with a user copy constructor, so the iterators live in memory as in retail), calls virtual slot 2 of the
// item unless its done flag is set.
#include "common.h"

struct Item {
    virtual void update();
    virtual void f1();
    virtual void draw();
    bool done;
};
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

struct Owner {
    List *list;
};

extern "C" void EntityOwnedEffectList_preDraw(Owner *self)
{
    for (Iter it = self->list->begin(); it != self->list->end(); ++it) {
        Item *item = *it;
        if (!item->done) item->draw();
    }
}
