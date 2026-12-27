// std::sort_heap(first, last, comp) on a vector<Obj *> with a key-at-offset-4 comparator
// (GCC 3.2 libstdc++ shape); sortSpuRegions_adjustHeap = __adjust_heap.
#include "common.h"
typedef int ptrdiff_t;

template <typename _Iterator>
class __normal_iterator {
protected:
    _Iterator _M_current;
public:
    __normal_iterator() : _M_current(_Iterator()) {}
    explicit __normal_iterator(const _Iterator &__i) : _M_current(__i) {}
    const _Iterator &base() const { return _M_current; }
    __normal_iterator operator--(int) { return __normal_iterator(_M_current--); }
    __normal_iterator operator-(const ptrdiff_t &__n) const { return __normal_iterator(_M_current - __n); }
};
template <typename _I>
inline ptrdiff_t operator-(const __normal_iterator<_I> &a, const __normal_iterator<_I> &b) { return a.base() - b.base(); }

struct Obj {
    s32 pad;
    u32 key;
};
struct Comp {
    bool operator()(const Obj *a, const Obj *b) const { return a->key < b->key; }
};
typedef __normal_iterator<Obj **> iterator;

extern "C" void sortSpuRegions_adjustHeap(iterator __first, ptrdiff_t __holeIndex, ptrdiff_t __len, Obj *__value, Comp __comp);

inline void __pop_heap(iterator __first, iterator __last, iterator __result, Obj *__value, Comp __comp) {
    *__result.base() = *__first.base();
    sortSpuRegions_adjustHeap(__first, ptrdiff_t(0), ptrdiff_t(__last - __first), __value, __comp);
}
inline void pop_heap(iterator __first, iterator __last, Comp __comp) {
    __pop_heap(__first, __last - 1, __last - 1, *(__last - 1).base(), __comp);
}

extern "C" void sortSpuRegions_sortHeap(iterator __first, iterator __last, Comp __comp) {
    while (__last - __first > 1)
        pop_heap(__first, __last--, __comp);
}
