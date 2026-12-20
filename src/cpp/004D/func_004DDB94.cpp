#include "common.h"

struct Item { u8 pad[8]; s32 priority; };

/* Minimal copy of the library list pieces this function instantiates. */
struct NodeBase { NodeBase *next, *prev; };
struct Node : NodeBase { Item *value; };
struct IterBase {
    NodeBase *node;
    IterBase(NodeBase *x) : node(x) {}
    IterBase() {}
    void incr() { node = node->next; }
    bool operator==(const IterBase &x) const { return node == x.node; }
    bool operator!=(const IterBase &x) const { return node != x.node; }
};
struct Iter : IterBase {
    Iter(Node *x) : IterBase(x) {}
    Iter() {}
    Iter(const Iter &x) : IterBase(x.node) {}
    Item *&operator*() const { return ((Node *)node)->value; }
    Iter &operator++() { this->incr(); return *this; }
    Iter operator++(int)
    {
        Iter tmp = *this;
        this->incr();
        return tmp;
    }
};
struct List;
extern "C" Node *func_004DDED4(List *, Item *const &);
struct List {
    Node *root;
    Iter begin() { return (Node *)root->next; }
    Iter end() { return root; }
    bool empty() const { return root->next == root; }
    Iter insert(Iter pos, Item *const &x)
    {
        Node *tmp = func_004DDED4(this, x);
        tmp->next = pos.node;
        tmp->prev = pos.node->prev;
        pos.node->prev->next = tmp;
        pos.node->prev = tmp;
        return tmp;
    }
    void push_back(Item *const &x) { insert(end(), x); }
};

extern "C" void func_004DDB94(List *list, Item *item)
{
    if (list->empty()) {
        list->push_back(item);
        return;
    }
    Iter it;
    for (it = list->begin(); it != list->end(); it++) {
        if (item->priority >= (*it)->priority) {
            list->insert(it, item);
            return;
        }
    }
    list->push_back(item);
}
