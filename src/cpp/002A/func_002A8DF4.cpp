#include "common.h"

struct Name;
struct Value;
extern "C" {
void func_002A850C(Value *, const Name *, void *, s32) throw();
void func_002A8724(Value *, const Value *) throw();
void *func_0044E420(unsigned int) throw();
}

struct Value {
    u8 d[0x90];
    Value(const Name *name, void *resource, s32 count) { func_002A850C(this, name, resource, count); }
    Value(const Value &o) throw() { func_002A8724(this, &o); }
};

inline void *operator new(unsigned int, void *p) throw() { return p; }

struct NodeBase {
    NodeBase *next;
    NodeBase *prev;
};

struct Node : NodeBase {
    u8 pad[8];
    Value data;
};

struct Iter {
    NodeBase *n;
    Iter(NodeBase *p) : n(p) {}
    Iter(const Iter &o) : n(o.n) {}
    Iter &operator--()
    {
        n = n->prev;
        return *this;
    }
    Value &operator*() const { return ((Node *)n)->data; }
};

struct List {
    Node *head;
    Iter end() { return Iter(head); }
    Iter insert(Iter pos, const Value &v)
    {
        Node *node = (Node *)func_0044E420(sizeof(Node));
        new (&node->data) Value(v);
        node->next = pos.n;
        node->prev = pos.n->prev;
        pos.n->prev->next = node;
        pos.n->prev = node;
        return Iter(node);
    }
    void push_back(const Value &v) { insert(end(), v); }
    Value &back() { return *--end(); }
};

struct Obj {
    List *list;
};

extern "C" Value *func_002A8DF4(Obj *self, const Name *name, void *resource, s32 count)
{
    self->list->push_back(Value(name, resource, count));
    return &self->list->back();
}
