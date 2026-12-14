// std::__uninitialized_copy_aux(first, last, result, __false_type) for a 64-byte record (GCC 3.2 libstdc++ shape):
// copy-constructs each element of [first, last) at result and returns the end of the copies. The same code is
// instantiated twice (0x00515894 and 0x005158F8).
#include "common.h"
typedef unsigned int size_t;
inline void *operator new(size_t, void *p) throw() { return p; }

struct Name {
    u128 a, b;
};
struct Vec {
    u128 v;
};
struct T {
    Name n;
    s32 c, d, e;
    Vec f;
    T(const T &o) : n(o.n), c(o.c), d(o.d), e(o.e), f(o.f) {}
};

template <typename _Iterator>
class __normal_iterator {
protected:
    _Iterator _M_current;
public:
    explicit __normal_iterator(const _Iterator &__i) : _M_current(__i) {}
    const _Iterator &base() const { return _M_current; }
    __normal_iterator &operator++() { ++_M_current; return *this; }
    T &operator*() const { return *_M_current; }
};
template <typename _I>
inline bool operator!=(const __normal_iterator<_I> &a, const __normal_iterator<_I> &b) { return a.base() != b.base(); }

typedef __normal_iterator<T *> iterator;
struct __false_type {};
template <class _T1, class _T2>
inline void _Construct(_T1 *__p, const _T2 &__value) { new ((void *)__p) _T1(__value); }

extern "C" T *func_00515894(iterator __first, iterator __last, T *__result, __false_type)
{
    T *__cur = __result;
    for (; __first != __last; ++__first, ++__cur)
        _Construct(&*__cur, *__first);
    return __cur;
}
