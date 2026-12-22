#include "common.h"
typedef unsigned int size_t;

extern "C" {
void func_0049C150(void *it);
void func_001EAFEC(void *p) throw();
void func_0041A3B0(void *p) throw();
s32 func_004CE128(void *t) throw();
s32 func_004CE0FC(void *t) throw();
}

struct Obj {
    ~Obj() { func_001EAFEC(this); }
    static void operator delete(void *p) { func_0041A3B0(p); }
};

struct NodeBase {
    int color;
    NodeBase *parent;
    NodeBase *left;
    NodeBase *right;
};
struct Node : NodeBase {
    int first;
    Obj *second;
};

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
    Node *header;
    size_t count;
    int cmp;
    Iter begin() { return (Node *)header->left; }
    Iter end() { return header; }
    void clear() { func_004CE128(this); }
    ~Tree() { func_004CE0FC(this); }
};

struct Pool {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual ~Pool() throw();
};

struct Mgr {
    s32 flag;
    Tree m;
    Pool *p10;
#ifdef VERSION_SCPS_15096
    Obj *p14;
    ~Mgr() {
        delete p14;
        delete p10;
    }
#else
    Pool *p14;
    Pool *p18;
    Pool *p1C;
    Pool *p20;
    Pool *p24;
    ~Mgr() {
        delete p10;
        delete p14;
        delete p18;
        delete p1C;
        delete p20;
        delete p24;
    }
#endif
    static void operator delete(void *p) { func_0041A3B0(p); }
};

extern "C" Mgr *D_0063F96C;

extern "C" void func_001EB590(void)
{
#ifndef VERSION_SCPS_15096
    for (Iter it = D_0063F96C->m.begin(); it != D_0063F96C->m.end(); ++it) {
        delete it->second;
    }
    D_0063F96C->m.clear();
#endif
    delete D_0063F96C;
    D_0063F96C = 0;
}
