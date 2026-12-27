// _ZSt24__uninitialized_copy_auxIN9__gnu_cxx17__normal_iteratorIPSsSt6vectorISsSaISsEEEES6_ET0_T_S8_S7_12__false_type: std::__uninitialized_copy_aux(first, last, result, __false_type) for a 4-byte class whose copy
// constructor is out of line (string_constructCopy) (GCC 3.2 libstdc++ shape)
typedef unsigned int size_t;
inline void *operator new(size_t, void *p) throw() { return p; }

struct T {
    int a;
    T(const T &o);
};
extern "C" void string_constructCopy(T *self, const T &o);
inline T::T(const T &o) { string_constructCopy(this, o); }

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

template <class _T1, class _T2>
inline void _Construct(_T1 *__p, const _T2 &__value) { new ((void *)__p) _T1(__value); }

struct __false_type {};
typedef __normal_iterator<T *> iterator;



extern "C" T *vector_uninitializedCopy_String(iterator __first, iterator __last, T *__result, __false_type) {
    T *__cur = __result;
    for (; __first != __last; ++__first, ++__cur)
        _Construct(&*__cur, *__first);
    return __cur;
}
