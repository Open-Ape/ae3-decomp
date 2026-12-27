// std::__adjust_heap(first, holeIndex, len, value, comp) (GCC 3.2 libstdc++) on a vector<Obj *> with a key-at-offset-4
// comparator; partner of sortSpuRegions_sortHeap (sort_heap) and sortSpuRegions_pushHeap (__push_heap).
#include "common.h"
typedef int ptrdiff_t;
struct Obj {
    s32 pad;
    u32 key;
};
template <typename _Iterator, typename _Ref>
class __normal_iterator {
protected:
    _Iterator _M_current;
public:
    __normal_iterator() : _M_current(_Iterator()) {}
    explicit __normal_iterator(const _Iterator &__i) : _M_current(__i) {}
    _Ref operator*() const { return *_M_current; }
    const _Iterator &base() const { return _M_current; }
    __normal_iterator operator+(const ptrdiff_t &__n) const { return __normal_iterator(_M_current + __n); }
};
struct Comp {
    bool operator()(const Obj *a, const Obj *b) const { return a->key < b->key; }
};
typedef __normal_iterator<Obj **, Obj *&> iterator;
extern "C" void sortSpuRegions_pushHeap(iterator __first, ptrdiff_t __holeIndex, ptrdiff_t __topIndex, Obj *__value, Comp __comp);
extern "C" void sortSpuRegions_adjustHeap(iterator __first, ptrdiff_t __holeIndex, ptrdiff_t __len, Obj *__value, Comp __comp) {
    ptrdiff_t __topIndex = __holeIndex;
    ptrdiff_t __secondChild = 2 * __holeIndex + 2;
    while (__secondChild < __len) {
        if (__comp(*(__first + __secondChild), *(__first + (__secondChild - 1))))
            __secondChild--;
        *(__first + __holeIndex) = *(__first + __secondChild);
        __holeIndex = __secondChild;
        __secondChild = 2 * (__secondChild + 1);
    }
    if (__secondChild == __len) {
        *(__first + __holeIndex) = *(__first + (__secondChild - 1));
        __holeIndex = __secondChild - 1;
    }
    sortSpuRegions_pushHeap(__first, __holeIndex, __topIndex, __value, __comp);
}
