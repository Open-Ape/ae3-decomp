#include "common.h"

struct Item {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    /* Tentative name for slot 4, called on non-null items before clearing the list. */
    virtual void release();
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

extern "C" void list_clear_EntityOwnedEffect(List *);

/* Deletes all small effects of a stage object and empties the list. */
extern "C" void EntityOwnedEffectList_deleteAll(Owner *self)
{
    for (Iter it = self->list->begin(); it != self->list->end(); ++it) {
        Item *item = *it;
        if (item) item->release();
    }
    list_clear_EntityOwnedEffect(self->list);
}
