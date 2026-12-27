// std::__unguarded_partition(first, last, pivot, comp) on a vector<Obj *> with a key-at-offset-4 comparator
// (GCC 3.2 libstdc++ shape); called from the introsort loop sortSpuRegions_introsort.
#include "common.h"
typedef int ptrdiff_t;
struct Obj;

template <typename _Iterator>
class __normal_iterator {
protected:
    _Iterator _M_current;
public:
    typedef Obj *&reference;
    __normal_iterator() : _M_current(_Iterator()) {}
    explicit __normal_iterator(const _Iterator &__i) : _M_current(__i) {}
    reference operator*() const { return *_M_current; }
    __normal_iterator &operator++() { ++_M_current; return *this; }
    __normal_iterator &operator--() { --_M_current; return *this; }
    const _Iterator &base() const { return _M_current; }
};
template <typename _I>
inline bool operator<(const __normal_iterator<_I> &a, const __normal_iterator<_I> &b) { return a.base() < b.base(); }

struct Obj {
    s32 pad;
    u32 key;
};
struct Comp {
    bool operator()(const Obj *a, const Obj *b) const { return a->key < b->key; }
};
typedef __normal_iterator<Obj **> iterator;

template <typename _I>
inline void iter_swap(_I __a, _I __b) {
    Obj *__tmp = *__a;
    *__a = *__b;
    *__b = __tmp;
}

extern "C" iterator sortSpuRegions_partition(iterator __first, iterator __last, Obj *__pivot, Comp __comp) {
    while (true) {
        while (__comp(*__first, __pivot))
            ++__first;
        --__last;
        while (__comp(__pivot, *__last))
            --__last;
        if (!(__first < __last))
            return __first;
        iter_swap(__first, __last);
        ++__first;
    }
}
