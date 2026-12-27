#include "common.h"
typedef unsigned int size_t;
typedef int ptrdiff_t;

struct T {
    s128 a;
    s128 b;
};

inline size_t __deque_buf_size(size_t __size) {
    return __size < 512 ? size_t(512 / __size) : size_t(1);
}

template <class _Tp>
struct _Deque_iterator {
    typedef _Deque_iterator _Self;
    typedef ptrdiff_t difference_type;
    typedef _Tp **_Map_pointer;
    static size_t _S_buffer_size() { return __deque_buf_size(sizeof(_Tp)); }

    _Tp *_M_cur;
    _Tp *_M_first;
    _Tp *_M_last;
    _Map_pointer _M_node;

    _Self &operator+=(difference_type __n) {
        difference_type __offset = __n + (_M_cur - _M_first);
        if (__offset >= 0 && __offset < difference_type(_S_buffer_size()))
            _M_cur += __n;
        else {
            difference_type __node_offset =
                __offset > 0 ? __offset / difference_type(_S_buffer_size())
                             : -difference_type((-__offset - 1) / _S_buffer_size()) - 1;
            _M_set_node(_M_node + __node_offset);
            _M_cur = _M_first + (__offset - __node_offset * difference_type(_S_buffer_size()));
        }
        return *this;
    }
    void _M_set_node(_Map_pointer __new_node) {
        _M_node = __new_node;
        _M_first = *__new_node;
        _M_last = _M_first + difference_type(_S_buffer_size());
    }
};

/* Moves a deque iterator in place by a signed number of entries, crossing block boundaries as needed. */
extern "C" _Deque_iterator<T> *deque_advanceIterator_Octaword(_Deque_iterator<T> *it, ptrdiff_t n) {
    return &(*it += n);
}
