/* The same with the iterators of the library: ChxNodeList_insert calls it. */
#include "common.h"
typedef unsigned int size_t;
inline void *operator new(size_t, void *p) throw() { return p; }

struct ChxNode {
    u64 v[18] __attribute__((aligned(16)));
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
    ChxNode &operator*() const { return *_M_current; }
};

template <typename _I>
inline bool operator!=(const __normal_iterator<_I> &a, const __normal_iterator<_I> &b) { return a.base() != b.base(); }

template <class _T1, class _T2>
inline void _Construct(_T1 *__p, const _T2 &__value) { new ((void *)__p) _T1(__value); }

struct __false_type {};
typedef __normal_iterator<ChxNode *> iterator;

extern "C" ChxNode *ChxNodeList_copyRange(iterator __first, iterator __last, ChxNode *__result, __false_type) {
    ChxNode *__cur = __result;
    for (; __first != __last; ++__first, ++__cur)
        _Construct(&*__cur, *__first);
    return __cur;
}
