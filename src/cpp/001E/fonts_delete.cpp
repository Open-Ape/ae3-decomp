#include "common.h"
typedef unsigned int size_t;

extern "C" {
void tree_incrementIterator(void *it);
void Font_destruct(void *p) throw();
void operator_delete(void *p) throw();
s32 FontMap_clear(void *t) throw();
s32 FontMap_destruct(void *t) throw();
}

struct Obj {
    ~Obj() { Font_destruct(this); }
    static void operator delete(void *p) { operator_delete(p); }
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
    void _M_increment() { tree_incrementIterator(this); }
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
    void clear() { FontMap_clear(this); }
    ~Tree() { FontMap_destruct(this); }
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
    static void operator delete(void *p) { operator_delete(p); }
};

extern "C" Mgr *D_0063F96C;

/* Deletes all loaded fonts and their buffers at the end of the text system. */
extern "C" void fonts_delete(void)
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
