#include "common.h"

struct Item_0051C3B0 {
    u8 pad0[0x114];
    s32 key;
};

static inline bool Less(Item_0051C3B0 *a, Item_0051C3B0 *b)
{
    s32 d = a->key - b->key;
    if (d != 0) {
        return d > 0;
    }
    return b < a;
}

struct Comp_0051C3B0 {
    bool operator()(Item_0051C3B0 *a, Item_0051C3B0 *b) const { return Less(a, b); }
};

template <typename _Iterator, typename _Ref>
class __normal_iterator {
protected:
    _Iterator _M_current;
public:
    explicit __normal_iterator(const _Iterator &__i) : _M_current(__i) {}
    __normal_iterator operator+(const int &__n) const { return __normal_iterator(_M_current + __n); }
    _Ref operator*() const { return *_M_current; }
};
typedef __normal_iterator<Item_0051C3B0 **, Item_0051C3B0 *&> iterator;

extern "C" void func_0051C3B0(iterator first, s32 hole, s32 top, Item_0051C3B0 *value, Comp_0051C3B0 comp)
{
    s32 parent = (hole - 1) / 2;
    while (hole > top && Less(*(first + parent), value)) {
        *(first + hole) = *(first + parent);
        hole = parent;
        parent = (hole - 1) / 2;
    }
    *(first + hole) = value;
}
