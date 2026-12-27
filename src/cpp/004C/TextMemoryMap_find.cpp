#include "common.h"
template <class T> struct less {
    bool operator()(const T &a, const T &b) const { return a < b; }
};
struct NodeBase {
    int _M_color;
    NodeBase *_M_parent;
    NodeBase *_M_left;
    NodeBase *_M_right;
};
struct Node : NodeBase {
    u32 _M_value_field;
};
struct IterBase {
    NodeBase *_M_node;
};
struct Iter : IterBase {
    Iter() {}
    Iter(Node *x) { _M_node = x; }
    Iter(const Iter &it) { _M_node = it._M_node; }
};
inline bool operator==(const IterBase &a, const IterBase &b) { return a._M_node == b._M_node; }
struct Tree {
    Node *_M_header;
    u32 _M_node_count;
    less<u32> _M_key_compare;
    Node *&_M_root() const { return (Node *&)_M_header->_M_parent; }
    static Node *&_S_left(Node *x) { return (Node *&)(x->_M_left); }
    static Node *&_S_right(Node *x) { return (Node *&)(x->_M_right); }
    static const u32 &_S_key(Node *x) { return x->_M_value_field; }
    Iter end() { return _M_header; }
    Iter find(const u32 &k);
    Iter lower_bound(const u32 &k);
};


/* Looks up a block of text memory by its address; gives the end of the map if it was not entered. */
extern "C" Iter TextMemoryMap_find(Tree *t, const u32 &__k) {
    Node *__y = t->_M_header;
    Node *__x = t->_M_root();
    while (__x != 0)
        if (!t->_M_key_compare(Tree::_S_key(__x), __k))
            __y = __x, __x = Tree::_S_left(__x);
        else
            __x = Tree::_S_right(__x);
    Iter __j = Iter(__y);
    return (__j == t->end() || t->_M_key_compare(__k, Tree::_S_key((Node *)__j._M_node))) ? t->end() : __j;
}
