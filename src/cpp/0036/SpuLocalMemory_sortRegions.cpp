// std::sort(v.begin(), v.end(), Cmp()) on a global vector<int> (GCC 3.2 libstdc++).
typedef int ptrdiff_t;

template <typename _Iterator>
class __normal_iterator {
protected:
    _Iterator _M_current;
public:
    __normal_iterator() : _M_current(_Iterator()) {}
    explicit __normal_iterator(const _Iterator &__i) : _M_current(__i) {}
    const _Iterator &base() const { return _M_current; }
};

template <typename _Iterator>
inline ptrdiff_t operator-(const __normal_iterator<_Iterator> &__lhs, const __normal_iterator<_Iterator> &__rhs)
{ return __lhs.base() - __rhs.base(); }

template <typename _Iterator>
inline bool operator==(const __normal_iterator<_Iterator> &__lhs, const __normal_iterator<_Iterator> &__rhs)
{ return __lhs.base() == __rhs.base(); }

typedef int T;
typedef __normal_iterator<T *> Iter;
struct Cmp {};

struct Vec {
    T *_M_start;
    T *_M_finish;
    T *_M_end_of_storage;
    Iter begin() { return Iter(_M_start); }
    Iter end() { return Iter(_M_finish); }
};

extern "C" Vec D_006981B8;
extern "C" void sortSpuRegions_introsort(Iter first, Iter last, int depth_limit, Cmp comp);
extern "C" void sortSpuRegions_finish(Iter first, Iter last, Cmp comp);

template <typename _Size>
inline _Size __lg(_Size __n)
{
    _Size __k;
    for (__k = 0; __n != 1; __n >>= 1) ++__k;
    return __k;
}

template <typename _RandomAccessIter, typename _Compare>
inline void sort(_RandomAccessIter __first, _RandomAccessIter __last, _Compare __comp)
{
    if (!(__first == __last)) {
        sortSpuRegions_introsort(__first, __last, __lg(__last - __first) * 2, __comp);
        sortSpuRegions_finish(__first, __last, __comp);
    }
}

extern "C" void SpuLocalMemory_sortRegions(void)
{
    sort(D_006981B8.begin(), D_006981B8.end(), Cmp());
}
