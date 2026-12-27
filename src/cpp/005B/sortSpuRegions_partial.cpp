// std::partial_sort(first, middle, last, comp) on a vector<Obj *> with a key-at-offset-4 comparator
// (GCC 3.2 libstdc++ shape); sortSpuRegions_adjustHeap = __adjust_heap, sortSpuRegions_sortHeap = sort_heap.
#include "common.h"
typedef int ptrdiff_t;
struct Obj;

template <typename _Iterator>
class __normal_iterator {
protected:
    _Iterator _M_current;
public:
    typedef ptrdiff_t difference_type;
    __normal_iterator() : _M_current(_Iterator()) {}
    explicit __normal_iterator(const _Iterator &__i) : _M_current(__i) {}
    typedef Obj *&reference;
    reference operator*() const { return *_M_current; }
    const _Iterator &base() const { return _M_current; }
    __normal_iterator &operator++() { ++_M_current; return *this; }
    __normal_iterator operator+(const ptrdiff_t &__n) const { return __normal_iterator(_M_current + __n); }
};
template <typename _I>
inline ptrdiff_t operator-(const __normal_iterator<_I> &a, const __normal_iterator<_I> &b) { return a.base() - b.base(); }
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

extern "C" void sortSpuRegions_adjustHeap(iterator __first, ptrdiff_t __holeIndex, ptrdiff_t __len, Obj *__value, Comp __comp);
extern "C" void sortSpuRegions_sortHeap(iterator __first, iterator __last, Comp __comp);

inline void make_heap(iterator __first, iterator __last, Comp __comp) {
    if (__last - __first < 2) return;
    ptrdiff_t __len = __last - __first;
    ptrdiff_t __parent = (__len - 2) / 2;
    while (true) {
        sortSpuRegions_adjustHeap(__first, __parent, __len, *(__first + __parent).base(), __comp);
        if (__parent == 0) return;
        __parent--;
    }
}

inline void __pop_heap(iterator __first, iterator __last, iterator __result, Obj *__value, Comp __comp) {
    *__result = *__first;
    sortSpuRegions_adjustHeap(__first, ptrdiff_t(0), ptrdiff_t(__last - __first), __value, __comp);
}

extern "C" void sortSpuRegions_partial(iterator __first, iterator __middle, iterator __last, Comp __comp) {
    make_heap(__first, __middle, __comp);
    for (iterator __i = __middle; __i < __last; ++__i)
        if (__comp(*__i, *__first))
            __pop_heap(__first, __middle, __i, (Obj *)(*__i), __comp);
    sortSpuRegions_sortHeap(__first, __middle, __comp);
}
