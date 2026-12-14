// Destructor (vtable D_006AD730): clears its active flag and deletes its list, whose destructor destroys the
// range [begin, end) through func_004CF00C before the base releases the storage (GCC 3.2 libstdc++ shape).
// Retail keeps both destructor copies: the base-object one (D2) at 0x001F099C and the complete-object one (D1) at
// 0x001F0A04.
// Needed for the match: 16-byte aligned iterators with a member-wise copy constructor; both node pointers are
// read before the first iterator temporary is built.
#include "common.h"
void operator delete(void *) throw();
struct NodeBase {
    NodeBase *next, *prev;
};
struct IterBase {
    NodeBase *node;
    IterBase(NodeBase *x) : node(x) {}
} __attribute__((aligned(16)));
struct Iter : IterBase {
    Iter(NodeBase *x) : IterBase(x) {}
    Iter(const Iter &x) : IterBase(x.node) {}
};
extern "C" s32 func_004CF00C(Iter first, Iter last, s32) throw();
struct B_004CF654 {
    NodeBase *head;
    ~B_004CF654() throw();
};
struct List : B_004CF654 {
    static void Destroy(NodeBase *first, NodeBase *last) throw() { func_004CF00C(Iter(first), Iter(last), 0); }
    ~List() throw() { Destroy(head->next, head); }
};
struct C_006AD728 {
    List *table;
    s32 f8;
    bool active;
    virtual void key();
    ~C_006AD728();
};

C_006AD728::~C_006AD728()
{
    active = false;
    delete table;
}
