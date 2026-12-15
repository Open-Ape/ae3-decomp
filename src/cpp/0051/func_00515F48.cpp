#include "common.h"

struct Pair_00515F48 {
    s16 a;
    s16 b;
};

static inline bool Same(const Pair_00515F48 &x, const Pair_00515F48 &k)
{
    return (x.a == k.a && x.b == k.b) || (x.a == k.b && x.b == k.a);
}

template <typename _Iterator, typename _Ref>
class __normal_iterator {
protected:
    _Iterator _M_current;
public:
    explicit __normal_iterator(const _Iterator &__i) : _M_current(__i) {}
    const _Iterator &base() const { return _M_current; }
    _Ref operator*() const { return *_M_current; }
    __normal_iterator &operator++() { ++_M_current; return *this; }
};
template <typename _I, typename _R>
inline bool operator!=(const __normal_iterator<_I, _R> &a, const __normal_iterator<_I, _R> &b) { return a.base() != b.base(); }
typedef __normal_iterator<Pair_00515F48 *, Pair_00515F48 &> iterator;

struct Vec_00515F48 {
    Pair_00515F48 *_M_start;
    Pair_00515F48 *_M_finish;
    Pair_00515F48 *_M_end_of_storage;
    iterator begin() { return iterator(_M_start); }
    iterator end() { return iterator(_M_finish); }
};

struct Obj_00515F48 {
    u8 pad0[0xC];
    Vec_00515F48 pairs;
};

extern "C" iterator func_0051627C(Vec_00515F48 *, iterator);
extern "C" iterator func_005162D8(Vec_00515F48 *, const Pair_00515F48 &);

extern "C" iterator func_00515F48(Obj_00515F48 *self, const Pair_00515F48 &key)
{
    for (iterator it = self->pairs.begin(); it != self->pairs.end(); ++it) {
        if (Same(*it, key)) {
            return func_0051627C(&self->pairs, it);
        }
    }
    return func_005162D8(&self->pairs, key);
}
