#include "common.h"
struct NodeBase {
    int color;
    NodeBase *parent;
    NodeBase *left;
    NodeBase *right;
};
struct Node : NodeBase {
    int first;
    void *second;
};
extern "C" void func_0049C150(void *it);
extern "C" s32 func_001EB080(void *p);

struct IterBase {
    NodeBase *_M_node;
    void _M_increment() { func_0049C150(this); }
};
struct Iter : IterBase {
    Iter() {}
    Iter(Node *n) { _M_node = n; }
    Iter(const Iter &o) { _M_node = o._M_node; }
    Iter &operator++() { _M_increment(); return *this; }
    Node *operator->() const { return (Node *)_M_node; }
};
inline bool operator!=(const IterBase &a, const IterBase &b) { return a._M_node != b._M_node; }
struct Tree {
    int pad;
    Node *header;
    Iter begin() { return (Node *)header->left; }
    Iter end() { return header; }
};
extern "C" Tree *D_0063F96C;
extern "C" s32 func_001EB098(void *p);


#ifdef VERSION_SCPS_15096
// The Japanese version keeps one text object instead of a map of them.
struct Single {
    char pad00[0x14];
    void *text;
};

extern "C" s32 func_001EB740(void)
{
    return func_001EB098(((Single *)D_0063F96C)->text);
}
#else
extern "C" void func_001EB740(void)
{
    for (Iter it = D_0063F96C->begin(); it != D_0063F96C->end(); ++it) {
        func_001EB098(it->second);
    }
}
#endif
