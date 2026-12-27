// std::__push_heap(first, holeIndex, topIndex, value, comp) (GCC 3.2 libstdc++) on a vector<Obj *> with a
// key-at-offset-4 comparator; heap partner of sortSpuRegions_sortHeap (sort_heap) and sortSpuRegions_adjustHeap (__adjust_heap). The
// comparator written with two returns (if (...) return true; return false;) leaves a label in the inlined loop test,
// so the while loop is not rotated (no iterator spill) and reorg fills the delay slots like retail.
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
    bool operator()(const Obj *a, const Obj *b) const { if (a->key < b->key) return true; return false; }
};
typedef __normal_iterator<Obj **, Obj *&> iterator;
extern "C" void sortSpuRegions_pushHeap(iterator __first, ptrdiff_t __holeIndex, ptrdiff_t __topIndex, Obj *__value, Comp __comp) {
    ptrdiff_t __parent = (__holeIndex - 1) / 2;
    while (__holeIndex > __topIndex && __comp(*(__first + __parent), __value)) {
        *(__first + __holeIndex) = *(__first + __parent);
        __holeIndex = __parent;
        __parent = (__holeIndex - 1) / 2;
    }
    *(__first + __holeIndex) = __value;
}
