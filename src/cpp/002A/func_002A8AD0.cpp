// Destructor: runs func_002A8870 on every value of its std::list (GCC 3.2 libstdc++ iterator shape, post-increment),
// then deletes the list and its second owned object. Retail keeps both destructor copies: the base-object one (D2)
// at 0x002A8AD0 and the complete-object one (D1) at 0x002A8B74.
// Needed for the match: the iterator base is 16-byte aligned with a member-wise copy constructor (each iterator
// temporary gets its own 16-byte stack slot but is copied as one word).
#include "common.h"
void operator delete(void *) throw();
struct Value {
    u8 pad[0x10];
};
extern "C" void func_002A8870(Value *);
struct NodeBase {
    NodeBase *next, *prev;
};
struct Node : NodeBase {
    u8 pad[8];
    Value value;
};
struct IterBase {
    NodeBase *node;
    IterBase(NodeBase *x) : node(x) {}
    void Incr() { node = node->next; }
    bool operator!=(const IterBase &o) const { return node != o.node; }
} __attribute__((aligned(16)));
struct Iter : IterBase {
    Iter(Node *x) : IterBase(x) {}
    Iter(const Iter &x) : IterBase(x.node) {}
    Iter operator++(int)
    {
        Iter t = *this;
        this->Incr();
        return t;
    }
    Value &operator*() const { return ((Node *)node)->value; }
};
struct B_0053D59C {
    Node *head;
    Iter begin() { return Iter((Node *)head->next); }
    Iter end() { return Iter(head); }
    ~B_0053D59C();
};
struct B_002A7F08 {
    ~B_002A7F08();
};
struct B_002A8AD0 {
    B_0053D59C *list;
    B_002A7F08 *other;
    ~B_002A8AD0();
};

B_002A8AD0::~B_002A8AD0()
{
    for (Iter i = list->begin(); i != list->end(); i++)
        func_002A8870(&*i);
    delete list;
    delete other;
}
