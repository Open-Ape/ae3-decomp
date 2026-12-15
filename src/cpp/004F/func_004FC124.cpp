// true when the std::vector<Pair> holds the pair (a, b).
#include "common.h"

struct Pair {
    s32 a;
    s32 b;
};

template <typename _Iterator, typename _Ref>
class __normal_iterator {
protected:
    _Iterator _M_current;
public:
    explicit __normal_iterator(const _Iterator &__i) : _M_current(__i) {}
    const _Iterator &base() const { return _M_current; }
    __normal_iterator operator+(const int &__n) const { return __normal_iterator(_M_current + __n); }
    _Ref operator*() const { return *_M_current; }
};
template <typename _IL, typename _IR, typename _RL, typename _RR>
inline int operator-(const __normal_iterator<_IL, _RL> &a, const __normal_iterator<_IR, _RR> &b) { return a.base() - b.base(); }
typedef __normal_iterator<Pair *, Pair &> iterator;
typedef __normal_iterator<const Pair *, const Pair &> const_iterator;

struct Vec {
    Pair *_M_start;
    Pair *_M_finish;
    Pair *_M_end_of_storage;
    iterator begin() { return iterator(_M_start); }
    const_iterator begin() const { return const_iterator(_M_start); }
    iterator end() { return iterator(_M_finish); }
    const_iterator end() const { return const_iterator(_M_finish); }
    u32 size() const { return u32(end() - begin()); }
    Pair &operator[](u32 n) { return *(begin() + n); }
};

extern "C" bool func_004FC124(void *self, Vec *v, s32 a, s32 b)
{
    for (u32 i = 0; i < v->size(); ++i) {
        if ((*v)[i].a == a && (*v)[i].b == b) {
            return true;
        }
    }
    return false;
}
