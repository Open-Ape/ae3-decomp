/* std::vector<PackageEntry>: uninitialized_copy with plain pointers, as the C++ library of the compiler (GCC 3.2) has it. The parts of the
 * library that it needs are repeated here with their own names. */
typedef unsigned int size_t;
inline void *operator new(size_t, void *p) throw() { return p; }

struct Elem16 { int a; int b; int c; int d; };

template <class _T1, class _T2>
inline void _Construct(_T1 *__p, const _T2 &__value) { new ((void *)__p) _T1(__value); }

extern "C" Elem16 *PackageEntryList_copyPlain(Elem16 *__first, Elem16 *__last, Elem16 *__result)
{
    Elem16 *__cur = __result;
    for (; __first != __last; ++__first, ++__cur)
        _Construct(&*__cur, *__first);
    return __cur;
}
