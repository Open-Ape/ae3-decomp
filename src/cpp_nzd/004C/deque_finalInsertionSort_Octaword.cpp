// std::__final_insertion_sort(deque<T>::iterator, deque<T>::iterator, Compare) (GCC 3.2 libstdc++ shape),
// 32-byte elements, 16 per deque node; called by the std::sort in TextKeyList_sort. Out of line: deque_advanceIterator_Octaword =
// iterator::operator+=, deque_incrementIterator_Octaword = operator++, deque_copyIterator_Octaword = the iterator copy constructor (only the copy
// passed to __unguarded_linear_insert inside the inlined __unguarded_insertion_sort is a call: the tree inliner's
// budget for that nest runs out there), deque_insertionSort_Octaword = __insertion_sort, deque_unguardedLinearInsert_Octaword =
// __unguarded_linear_insert (names in config/cpp_symbols.txt). The copy constructor must be written
// with assignments in its body: with mem-initializers it is small enough to be inlined in the loop too.
// No divide-by-zero trap (the deque code of this module is built with -mno-check-zero-division, as deque_advanceIterator_Octaword).
#include "common.h"
typedef int ptrdiff_t;
typedef unsigned int size_t;

struct T {
    s128 a;
    s128 b;
};

struct Compare {
    bool operator()(const T &, const T &) const;
};

inline size_t __deque_buf_size(size_t __size) { return __size < 512 ? size_t(512 / __size) : size_t(1); }

template <class _Tp>
struct _Deque_iterator {
    typedef _Deque_iterator _Self;
    typedef ptrdiff_t difference_type;
    typedef _Tp **_Map_pointer;
    typedef _Tp value_type;
    _Tp *_M_cur;
    _Tp *_M_first;
    _Tp *_M_last;
    _Map_pointer _M_node;

    static size_t _S_buffer_size() { return __deque_buf_size(sizeof(_Tp)); }
    _Deque_iterator(const _Self &__x) {
        _M_cur = __x._M_cur;
        _M_first = __x._M_first;
        _M_last = __x._M_last;
        _M_node = __x._M_node;
    }
    _Tp &operator*() const { return *_M_cur; }
    difference_type operator-(const _Self &__x) const {
        return difference_type(_S_buffer_size()) * (_M_node - __x._M_node - 1) + (_M_cur - _M_first) +
               (__x._M_last - __x._M_cur);
    }
    _Self &operator++();
    _Self &operator+=(difference_type __n);
    _Self operator+(difference_type __n) const {
        _Self __tmp = *this;
        return __tmp += __n;
    }
    bool operator==(const _Self &__x) const { return _M_cur == __x._M_cur; }
    bool operator!=(const _Self &__x) const { return !(*this == __x); }
    void _M_set_node(_Map_pointer __new_node) {
        _M_node = __new_node;
        _M_first = *__new_node;
        _M_last = _M_first + difference_type(_S_buffer_size());
    }
};

typedef _Deque_iterator<T> It;

template <class _RandomAccessIter, class _Compare>
void __insertion_sort(_RandomAccessIter __first, _RandomAccessIter __last, _Compare __comp);
template <class _RandomAccessIter, class _Tp, class _Compare>
void __unguarded_linear_insert(_RandomAccessIter __last, _Tp __val, _Compare __comp);

template <class _RandomAccessIter, class _Compare>
inline void __unguarded_insertion_sort(_RandomAccessIter __first, _RandomAccessIter __last, _Compare __comp) {
    typedef typename _RandomAccessIter::value_type _ValueType;

    for (_RandomAccessIter __i = __first; __i != __last; ++__i)
        __unguarded_linear_insert(__i, _ValueType(*__i), __comp);
}

extern "C" void deque_finalInsertionSort_Octaword(It __first, It __last, Compare __comp) {
    if (__last - __first > 16) {
        __insertion_sort(__first, __first + 16, __comp);
        __unguarded_insertion_sort(__first + 16, __last, __comp);
    } else
        __insertion_sort(__first, __last, __comp);
}
