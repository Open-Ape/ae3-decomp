// std::_Rb_tree<K,V,...>::find(const K&) (GCC 3.2 libstdc++ shape)
extern "C" {
int string_compare(const void *, const void *);
}

struct _Rb_tree_node_base {
    int _M_color;
    _Rb_tree_node_base *_M_parent;
    _Rb_tree_node_base *_M_left;
    _Rb_tree_node_base *_M_right;
};
struct _Rb_tree_node : _Rb_tree_node_base {
    char _M_value_field[1];
};

struct iterator {
    _Rb_tree_node_base *_M_node;
    iterator() {}
    iterator(_Rb_tree_node *__x) { _M_node = __x; }
    iterator(const iterator &__it) { _M_node = __it._M_node; }
};
inline bool operator==(const iterator &a, const iterator &b) { return a._M_node == b._M_node; }

struct Key;
inline bool operator<(const Key &a, const Key &b) { return string_compare(&a, &b) < 0; }
struct key_compare {
    bool operator()(const void *a, const void *b) const { return *(const Key *)a < *(const Key *)b; }
};

struct _Rb_tree {
    _Rb_tree_node *_M_header;
    key_compare _M_key_compare;
    _Rb_tree_node *&_M_root() const { return (_Rb_tree_node *&)_M_header->_M_parent; }
    static _Rb_tree_node *&_S_left(_Rb_tree_node *x) { return (_Rb_tree_node *&)x->_M_left; }
    static _Rb_tree_node *&_S_right(_Rb_tree_node *x) { return (_Rb_tree_node *&)x->_M_right; }
    static const void *_S_key(_Rb_tree_node *x) { return x->_M_value_field + 0; }
    iterator end() { return iterator(_M_header); }
};



extern "C" iterator tree_find_SoundResourceSlot(_Rb_tree *t, const void *__k) {
    _Rb_tree_node *__y = t->_M_header;
    _Rb_tree_node *__x = t->_M_root();
    while (__x != 0)
        if (!t->_M_key_compare(_Rb_tree::_S_key(__x), __k))
            __y = __x, __x = _Rb_tree::_S_left(__x);
        else
            __x = _Rb_tree::_S_right(__x);
    iterator __j = iterator(__y);
    return (__j == t->end() || t->_M_key_compare(__k, _Rb_tree::_S_key((_Rb_tree_node *)__j._M_node))) ? t->end() : __j;
}
