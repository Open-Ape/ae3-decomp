// Element strides imply a vector of groups, each containing a vector of 44-byte elements.
#include "common.h"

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

template <typename T>
struct Vec {
    T *_M_start;
    T *_M_finish;
    T *_M_end_of_storage;
    __normal_iterator<T *, T &> begin() { return __normal_iterator<T *, T &>(_M_start); }
    __normal_iterator<T *, T &> end() { return __normal_iterator<T *, T &>(_M_finish); }
    u32 size() { return u32(end() - begin()); }
    T &operator[](u32 n) { return *(begin() + n); }
};

struct Leaf {
    u8 pad[44];
};

struct Group {
    s32 pad0;
    Vec<Leaf> leaves;
};

struct Obj {
    s32 pad0;
    Vec<Group> groups;
};

extern "C" void func_004ECFA4(Obj *self)
{
    u32 i = 0;
    /* matching device: test the outer range as a word and lay out its body after the return. */
    while ((s32)__builtin_expect(i < self->groups.size(), 0) != 0)
    {
        Group &g = self->groups[i];
        for (u32 j = 0; j < g.leaves.size(); ++j) {
        }
        ++i;
    }
    return;
}
