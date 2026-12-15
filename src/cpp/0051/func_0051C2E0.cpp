#include "common.h"

struct Item_0051C2E0 {
    u8 pad0[0x114];
    s32 key;
};

static inline bool Less(Item_0051C2E0 *a, Item_0051C2E0 *b)
{
    s32 d = a->key - b->key;
    if (d != 0) {
        return d > 0;
    }
    return b < a;
}

struct Comp_0051C2E0 {
    bool operator()(Item_0051C2E0 *a, Item_0051C2E0 *b) const { return Less(a, b); }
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
typedef __normal_iterator<Item_0051C2E0 **, Item_0051C2E0 *&> iterator;

extern "C" void func_0051C3B0(iterator first, s32 hole, s32 top, Item_0051C2E0 *value, Comp_0051C2E0 comp);

extern "C" void func_0051C2E0(iterator first, s32 hole, s32 len, Item_0051C2E0 *value, Comp_0051C2E0 comp)
{
    s32 top = hole;
    s32 second = 2 * hole + 2;
    while (second < len) {
        if (comp(*(first + second), *(first + (second - 1))))
            second--;
        *(first + hole) = *(first + second);
        hole = second;
        second = 2 * (second + 1);
    }
    if (second == len) {
        *(first + hole) = *(first + (second - 1));
        hole = second - 1;
    }
    func_0051C3B0(first, hole, top, value, comp);
}
