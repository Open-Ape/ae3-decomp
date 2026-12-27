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
    Iter upper_bound(const u32 &k);
};
inline Iter Tree::upper_bound(const u32 &__k)
{
    Node *__y = _M_header;
    Node *__x = _M_root();
    while (__x != 0)
        if (_M_key_compare(__k, _S_key(__x)))
            __y = __x, __x = _S_left(__x);
        else
            __x = _S_right(__x);
    return Iter(__y);
}


/* Finds the first tracked allocation strictly above an address, returning the end iterator if none qualifies. */
extern "C" Iter TextMemoryMap_upperBound(Tree *t, const u32 &k) { return t->upper_bound(k); }
