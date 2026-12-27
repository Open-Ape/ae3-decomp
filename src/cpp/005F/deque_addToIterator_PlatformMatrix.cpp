// Reconstructed container operation with placeholder class and field names.
#include "common.h"
typedef int ptrdiff_t;

struct T;

template <class _Tp>
struct _Deque_iterator {
    typedef _Deque_iterator _Self;
    typedef ptrdiff_t difference_type;
    typedef _Tp **_Map_pointer;

    _Tp *_M_cur;
    _Tp *_M_first;
    _Tp *_M_last;
    _Map_pointer _M_node;

    _Deque_iterator(const _Self &__x)
        : _M_cur(__x._M_cur), _M_first(__x._M_first), _M_last(__x._M_last), _M_node(__x._M_node) {}
    _Self &operator+=(difference_type __n);
    _Self operator+(difference_type __n) const {
        _Self __tmp = *this;
        return __tmp += __n;
    }
};

extern "C" _Deque_iterator<T> *deque_advanceIterator_PlatformMatrix(_Deque_iterator<T> *it, ptrdiff_t n);
template <>
inline _Deque_iterator<T> &_Deque_iterator<T>::operator+=(difference_type __n) {
    return *deque_advanceIterator_PlatformMatrix(this, __n);
}
extern "C" _Deque_iterator<T> *deque_advanceIterator_PlatformMatrix(_Deque_iterator<T> *it, ptrdiff_t n);


extern "C" _Deque_iterator<T> deque_addToIterator_PlatformMatrix(const _Deque_iterator<T> *it, ptrdiff_t n) {
    return *it + n;
}
