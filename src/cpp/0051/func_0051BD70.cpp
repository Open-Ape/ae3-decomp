#include "common.h"

struct Item_0051BD70 {
    u8 pad0[0x114];
    s32 key;
};

static inline bool Less(Item_0051BD70 *a, Item_0051BD70 *b)
{
    s32 d = a->key - b->key;
    if (d != 0) {
        return d > 0;
    }
    return b < a;
}

template <typename _Iterator, typename _Ref>
class __normal_iterator {
protected:
    _Iterator _M_current;
public:
    explicit __normal_iterator(const _Iterator &__i) : _M_current(__i) {}
    __normal_iterator operator+(const int &__n) const { return __normal_iterator(_M_current + __n); }
    _Ref operator*() const { return *_M_current; }
    __normal_iterator &operator++() { ++_M_current; return *this; }
    __normal_iterator &operator--() { --_M_current; return *this; }
    const _Iterator &base() const { return _M_current; }
};
typedef __normal_iterator<Item_0051BD70 **, Item_0051BD70 *&> iterator;

template <typename _I, typename _R>
inline bool operator<(const __normal_iterator<_I, _R> &a, const __normal_iterator<_I, _R> &b) { return a.base() < b.base(); }

static inline void iter_swap(iterator a, iterator b)
{
    Item_0051BD70 *t = *a;
    *a = *b;
    *b = t;
}

struct Comp_0051BD70 {};

extern "C" iterator func_0051BD70(iterator first, iterator last, Item_0051BD70 *pivot, Comp_0051BD70)
{
    while (true) {
        while (Less(*first, pivot))
            ++first;
        --last;
        while (Less(pivot, *last))
            --last;
        if (!(first < last))
            return first;
        iter_swap(first, last);
        ++first;
    }
}
