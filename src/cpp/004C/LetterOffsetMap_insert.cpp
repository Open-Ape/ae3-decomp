// std::_Rb_tree<unsigned int, V, ...>::insert_unique(const V&) (GCC 3.2 libstdc++ shape)
// _ZNSt22_Rb_tree_base_iterator12_M_decrementEv = _Rb_tree_base_iterator::_M_decrement, LetterOffsetMap_insertNode = _M_insert(x, y, v).
extern "C" {
void _ZNSt22_Rb_tree_base_iterator12_M_decrementEv(void *);
}

struct _Rb_tree_node_base {
    int _M_color;
    _Rb_tree_node_base *_M_parent;
    _Rb_tree_node_base *_M_left;
    _Rb_tree_node_base *_M_right;
};
struct _Rb_tree_node : _Rb_tree_node_base {
    unsigned int _M_value_field;
};

struct _Rb_tree_base_iterator {
    _Rb_tree_node_base *_M_node;
    void _M_decrement() { _ZNSt22_Rb_tree_base_iterator12_M_decrementEv(this); }
};
struct iterator : _Rb_tree_base_iterator {
    iterator() {}
    iterator(_Rb_tree_node *__x) { _M_node = __x; }
    iterator(const iterator &__it) { _M_node = __it._M_node; }
    iterator &operator--() { _M_decrement(); return *this; }
};
inline bool operator==(const iterator &a, const iterator &b) { return a._M_node == b._M_node; }

struct key_compare {
    bool operator()(const unsigned int &a, const unsigned int &b) const { return a < b; }
};

struct pair_ib {
    iterator first;
    bool second;
    pair_ib(const iterator &a, const bool &b) : first(a), second(b) {}
};

typedef unsigned int value_type;

struct _Rb_tree {
    _Rb_tree_node *_M_header;
    key_compare _M_key_compare;
    _Rb_tree_node *&_M_root() const { return (_Rb_tree_node *&)_M_header->_M_parent; }
    static _Rb_tree_node *&_S_left(_Rb_tree_node *x) { return (_Rb_tree_node *&)x->_M_left; }
    static _Rb_tree_node *&_S_right(_Rb_tree_node *x) { return (_Rb_tree_node *&)x->_M_right; }
    static const unsigned int &_S_key(_Rb_tree_node *x) { return x->_M_value_field; }
    iterator begin() { return iterator((_Rb_tree_node *)_M_header->_M_left); }
    iterator _M_insert(_Rb_tree_node_base *x, _Rb_tree_node_base *y, const value_type &v);
};

extern "C" iterator LetterOffsetMap_insertNode(_Rb_tree *, _Rb_tree_node_base *, _Rb_tree_node_base *, const value_type &);
inline iterator _Rb_tree::_M_insert(_Rb_tree_node_base *x, _Rb_tree_node_base *y, const value_type &v) {
    return LetterOffsetMap_insertNode(this, x, y, v);
}

extern "C" pair_ib LetterOffsetMap_insert(_Rb_tree *t, const value_type &__v) {
    _Rb_tree_node *__y = t->_M_header;
    _Rb_tree_node *__x = t->_M_root();
    bool __comp = true;
    while (__x != 0) {
        __y = __x;
        __comp = t->_M_key_compare(__v, _Rb_tree::_S_key(__x));
        __x = __comp ? _Rb_tree::_S_left(__x) : _Rb_tree::_S_right(__x);
    }
    iterator __j = iterator(__y);
    if (__comp) {
        if (__j == t->begin())
            return pair_ib(t->_M_insert(__x, __y, __v), true);
        else
            --__j;
    }
    if (t->_M_key_compare(_Rb_tree::_S_key((_Rb_tree_node *)__j._M_node), __v))
        return pair_ib(t->_M_insert(__x, __y, __v), true);
    return pair_ib(__j, false);
}
