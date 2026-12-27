#include "common.h"
typedef int ptrdiff_t;

struct T {
    s128 a;
    s128 b;
};

template <class _Tp>
struct _Deque_iterator {
    typedef _Deque_iterator _Self;
    typedef ptrdiff_t difference_type;
    _Tp *_M_cur;
    _Tp *_M_first;
    _Tp *_M_last;
    _Tp **_M_node;

    _Deque_iterator(const _Self &__x)
        : _M_cur(__x._M_cur), _M_first(__x._M_first), _M_last(__x._M_last), _M_node(__x._M_node) {}
    _Self &operator+=(difference_type __n);
    _Self &operator-=(difference_type __n) { return *this += -__n; }
    _Self operator-(difference_type __n) const {
        _Self __tmp = *this;
        return __tmp -= __n;
    }
};

/* Gives the place that lies some elements in front of a place in a deque of names. */
extern "C" _Deque_iterator<T> deque_subtractFromIterator_Octaword(const _Deque_iterator<T> *self, ptrdiff_t n)
{
    return *self - n;
}
