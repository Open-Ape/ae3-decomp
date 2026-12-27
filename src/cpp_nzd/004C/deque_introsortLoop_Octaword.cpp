// std::__introsort_loop<deque<T>::iterator, int, Compare> (GCC 3.2 libstdc++ sort), 32-byte elements, 16 per node.
// deque_advanceIterator_Octaword = iterator operator+=, deque_partialSort_Octaword = partial_sort, deque_median_Octaword = __median,
// deque_unguardedPartition_Octaword = __unguarded_partition.
#include "common.h"
typedef int ptrdiff_t;
typedef unsigned int size_t;

struct T {
    s128 a;
    s128 b;
};
struct Cmp {};
inline size_t __deque_buf_size(size_t __size) {
    return __size < 512 ? size_t(512 / __size) : size_t(1);
}

template <class _Tp>
struct _Deque_iterator;
extern "C" _Deque_iterator<T> *deque_advanceIterator_Octaword(_Deque_iterator<T> *it, ptrdiff_t n);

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

    _Deque_iterator(const _Self &__x)
        : _M_cur(__x._M_cur), _M_first(__x._M_first), _M_last(__x._M_last), _M_node(__x._M_node) {}
    _Tp &operator*() const { return *_M_cur; }
    difference_type operator-(const _Self &__x) const {
        return difference_type(_S_buffer_size()) * (_M_node - __x._M_node - 1) +
            (_M_cur - _M_first) + (__x._M_last - __x._M_cur);
    }
    _Self &operator+=(difference_type __n) { return *deque_advanceIterator_Octaword(this, __n); }
    _Self operator+(difference_type __n) const {
        _Self __tmp = *this;
        return __tmp += __n;
    }
    _Self &operator-=(difference_type __n) { return *this += -__n; }
    _Self operator-(difference_type __n) const {
        _Self __tmp = *this;
        return __tmp -= __n;
    }
};
typedef _Deque_iterator<T> It;

extern "C" {
void deque_partialSort_Octaword(It first, It middle, It last, Cmp comp);
const T &deque_median_Octaword(const T &a, const T &b, const T &c, Cmp comp);
It deque_unguardedPartition_Octaword(It first, It last, T pivot, Cmp comp);
}

extern "C" void deque_introsortLoop_Octaword(It first, It last, int depth_limit, Cmp comp)
{
    while (last - first > 16) {
        if (depth_limit == 0) {
            deque_partialSort_Octaword(first, last, last, comp);
            return;
        }
        --depth_limit;
        It cut = deque_unguardedPartition_Octaword(first, last,
                               T(deque_median_Octaword(*first, *(first + (last - first) / 2), *(last - 1), comp)), comp);
        deque_introsortLoop_Octaword(cut, last, depth_limit, comp);
        last = cut;
    }
}
