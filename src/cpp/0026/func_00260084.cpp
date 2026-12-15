/* Drops entries from the front of a time-ordered std::list while the following entry's time is <= t
   (GCC 3.2 list shape: iterator temporaries live on the stack; nodes freed with free). */
#include "common.h"

extern "C" void free(void *);

struct NodeBase {
    NodeBase *next;
    NodeBase *prev;
};

struct Node : NodeBase {
    s32 key;
    f32 time;
};

struct Iter {
    NodeBase *n;
    Iter(NodeBase *p) : n(p) {}
    Iter(const Iter &o) : n(o.n) {}
    Iter &operator++()
    {
        n = n->next;
        return *this;
    }
    Iter operator++(int)
    {
        Iter tmp = *this;
        n = n->next;
        return tmp;
    }
    bool operator==(const Iter &o) const { return n == o.n; }
    bool operator!=(const Iter &o) const { return n != o.n; }
    Node *operator->() const { return (Node *)n; }
};

struct List {
    Node *head;
    Iter begin() { return Iter(head->next); }
    Iter end() { return Iter(head); }
    Iter erase(Iter pos)
    {
        NodeBase *node = pos.n;
        NodeBase *next = node->next;
        NodeBase *prev = node->prev;
        prev->next = next;
        next->prev = prev;
        free(node);
        return Iter(next);
    }
};

extern "C" void func_00260084(List *l, f32 t)
{
    Iter it = l->begin();
    while (it != l->end()) {
        Iter next = it;
        next++;
        if (next == l->end())
            return;
        if (!(next->time <= t))
            return;
        it = l->erase(it);
    }
}
