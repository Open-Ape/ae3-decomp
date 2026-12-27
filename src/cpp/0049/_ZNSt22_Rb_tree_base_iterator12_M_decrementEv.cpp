#include "common.h"

/* std::_Rb_tree_base_iterator::_M_decrement() (libstdc++ GCC 3.2). */
struct _Rb_tree_node_base {
    s32 _M_color;
    _Rb_tree_node_base *_M_parent;
    _Rb_tree_node_base *_M_left;
    _Rb_tree_node_base *_M_right;
};

struct _Rb_tree_base_iterator {
    _Rb_tree_node_base *_M_node;
};

extern "C" void _ZNSt22_Rb_tree_base_iterator12_M_decrementEv(_Rb_tree_base_iterator *it) {
    if (it->_M_node->_M_color == 0 && it->_M_node->_M_parent->_M_parent == it->_M_node) {
        it->_M_node = it->_M_node->_M_right;
    } else if (it->_M_node->_M_left != 0) {
        _Rb_tree_node_base *__y = it->_M_node->_M_left;
        while (__y->_M_right != 0) {
            __y = __y->_M_right;
        }
        it->_M_node = __y;
    } else {
        _Rb_tree_node_base *__y = it->_M_node->_M_parent;
        while (it->_M_node == __y->_M_left) {
            it->_M_node = __y;
            __y = __y->_M_parent;
        }
        it->_M_node = __y;
    }
}
