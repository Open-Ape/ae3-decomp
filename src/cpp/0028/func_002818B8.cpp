#include "common.h"

struct Obj;
typedef Obj *Value;
extern "C" void *func_0044E420(unsigned int) throw();
inline void *operator new(unsigned int, void *p) throw() { return p; }

struct NodeBase {
    NodeBase *next;
    NodeBase *prev;
};

struct Node : NodeBase {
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


struct Manager { List *list; };
extern "C" void func_0027F238(Obj *, void *);
extern "C" void func_0027F7FC(Obj *, int);

extern "C" Obj *func_002818B8(Manager *m, void *name)
{
    Obj *obj = (Obj *)operator new(0x70);
    func_0027F238(obj, name);
    if (m->list->head->next != m->list->head)
        func_0027F7FC(obj, 1);
    /* matching device: keep the inserted value on the stack during node allocation */
    Obj *value = obj;
    List *list = m->list;
    asm("" : "+m"(value));
    list->push_back(value);
    return obj;
}
