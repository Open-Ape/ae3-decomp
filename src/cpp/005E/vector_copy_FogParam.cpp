// vector_copy_FogParam: std::__uninitialized_copy_aux(first, last, result, __false_type) for a 64-byte element of four
// 128-bit words (GCC 3.2 libstdc++ shape); called out of line by vector_insert_I3rProperty (vector<T>::_M_insert_aux).
#include "common.h"
typedef unsigned int size_t;
inline void *operator new(size_t, void *p) throw() { return p; }

struct T {
    u128 a, b, c, d;
    ~T() {}
};

template <typename _Iterator>
class __normal_iterator {
protected:
    _Iterator _M_current;
public:
    __normal_iterator() : _M_current(_Iterator()) {}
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

extern "C" iterator vector_copy_FogParam(iterator __first, iterator __last, iterator __result, __false_type) throw()
{
    iterator __cur = __result;
    for (; __first != __last; ++__first, ++__cur)
        _Construct(&*__cur, *__first);
    return __cur;
}
