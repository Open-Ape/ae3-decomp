#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
struct Name { v4si a, b; };

struct Rep { u32 len, cap; s32 ref; };
extern "C" const char D_0072BFB4;
static inline void assign(char &c1, const char &c2) { c1 = c2; }
struct Str {
    char *p;
    Rep *rep() const { return &((Rep *)p)[-1]; }
    u32 size() const { return rep()->len; }
    const char *c_str() const { u32 n = size(); assign(p[n], D_0072BFB4); return p; }
};

struct NodeBase {
    int color;
    NodeBase *parent;
    NodeBase *left;
    NodeBase *right;
};
struct Node : NodeBase {
    Str first;
};
extern "C" void func_0049C150(void *it);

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
    s32 pad[4];
    Node *header;
    Iter begin() { return (Node *)header->left; }
    Iter end() { return header; }
};

struct Owner {
    s32 pad[5];
    Tree *tree;
};

extern "C" {
Name Octaword_fromText(const char *s) throw();
s32 func_001E19E8(void *a, const Name &n) throw();
s32 func_001E1BB0(void *a) throw();
}

extern "C" void func_001E775C(Owner *self, void *arg)
{
    for (Iter it = self->tree->begin(); it != self->tree->end(); ++it) {
        func_001E19E8(arg, Octaword_fromText(it->first.c_str()));
    }
    func_001E1BB0(arg);
}
