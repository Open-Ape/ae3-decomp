// std::__insertion_sort<vector<T *>::iterator, Compare> (GCC 3.2 libstdc++ sort).
// vector_copyBackward_SpuRegion = copy_backward on raw pointers (memmove), sortSpuRegions_linearInsert = __unguarded_linear_insert.
typedef int ptrdiff_t;

struct Elem { unsigned int f0; unsigned int key; };
typedef Elem *T;

template <typename _Iterator>
class __normal_iterator {
protected:
    _Iterator _M_current;
public:
    typedef T &reference;
    __normal_iterator() : _M_current(_Iterator()) {}
    explicit __normal_iterator(const _Iterator &__i) : _M_current(__i) {}
    reference operator*() const { return *_M_current; }
    __normal_iterator &operator++() { ++_M_current; return *this; }
    __normal_iterator operator+(const ptrdiff_t &__n) const { return __normal_iterator(_M_current + __n); }
    const _Iterator &base() const { return _M_current; }
};

template <typename _Iterator>
inline bool operator==(const __normal_iterator<_Iterator> &__lhs, const __normal_iterator<_Iterator> &__rhs)
{ return __lhs.base() == __rhs.base(); }

template <typename _Iterator>
inline bool operator!=(const __normal_iterator<_Iterator> &__lhs, const __normal_iterator<_Iterator> &__rhs)
{ return __lhs.base() != __rhs.base(); }

typedef __normal_iterator<T *> Iter;
struct Cmp {
    bool operator()(const T a, const T b) const { return a->key < b->key; }
};

extern "C" T *vector_copyBackward_SpuRegion(const T *first, const T *last, T *result);
extern "C" void sortSpuRegions_linearInsert(Iter __last, T __val, Cmp __comp);

static inline Iter copy_backward(Iter __first, Iter __last, Iter __result)
{
    return Iter(vector_copyBackward_SpuRegion(__first.base(), __last.base(), __result.base()));
}

extern "C" void sortSpuRegions_insertion(Iter __first, Iter __last, Cmp __comp)
{
    if (__first == __last) return;
    for (Iter __i = __first + 1; __i != __last; ++__i) {
        T __val = *__i;
        if (__comp(__val, *__first)) {
            copy_backward(__first, __i, __i + 1);
            *__first = __val;
        } else
            sortSpuRegions_linearInsert(__i, __val, __comp);
    }
}
