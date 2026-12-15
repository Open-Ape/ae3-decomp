#include "common.h"

struct Item_0051BB74 {
    u8 pad0[0x114];
    s32 key;
};

static inline bool Less(Item_0051BB74 *a, Item_0051BB74 *b)
{
    s32 d = a->key - b->key;
    if (d != 0) {
        return d > 0;
    }
    return b < a;
}

struct Comp_0051BB74 {
    bool operator()(Item_0051BB74 *a, Item_0051BB74 *b) const { return Less(a, b); }
};

template <typename _Iterator, typename _Ref>
class __normal_iterator {
protected:
    _Iterator _M_current;
public:
    explicit __normal_iterator(const _Iterator &__i) : _M_current(__i) {}
    __normal_iterator operator+(const int &__n) const { return __normal_iterator(_M_current + __n); }
    _Ref operator*() const { return *_M_current; }
    __normal_iterator &operator++() { ++_M_current; return *this; }
    const _Iterator &base() const { return _M_current; }
};
typedef __normal_iterator<Item_0051BB74 **, Item_0051BB74 *&> iterator;

template <typename _I, typename _R>
inline bool operator<(const __normal_iterator<_I, _R> &a, const __normal_iterator<_I, _R> &b) { return a.base() < b.base(); }
template <typename _I, typename _R>
inline s32 operator-(const __normal_iterator<_I, _R> &a, const __normal_iterator<_I, _R> &b) { return a.base() - b.base(); }

extern "C" void func_0051C2E0(iterator first, s32 hole, s32 len, Item_0051BB74 *value, Comp_0051BB74 comp);
extern "C" void func_0051C26C(iterator first, iterator last, Comp_0051BB74 comp);

static inline void make_heap(iterator first, iterator last, Comp_0051BB74 comp)
{
    if (last - first < 2)
        return;
    s32 len = last - first;
    s32 parent = (len - 2) / 2;
    while (true) {
        func_0051C2E0(first, parent, len, *(first + parent), comp);
        if (parent == 0)
            return;
        parent--;
    }
}

static inline void pop_heap(iterator first, iterator last, iterator result, Item_0051BB74 *value, Comp_0051BB74 comp)
{
    *result = *first;
    func_0051C2E0(first, 0, last - first, value, comp);
}

extern "C" void func_0051BB74(iterator first, iterator middle, iterator last, Comp_0051BB74 comp)
{
    make_heap(first, middle, comp);
    for (iterator i = middle; i < last; ++i)
        if (Less(*i, *first))
            pop_heap(first, middle, i, *i, comp);
    func_0051C26C(first, middle, comp);
}
