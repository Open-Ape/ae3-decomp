// std::__introsort_loop<vector<T>::iterator, int, Compare> (GCC 3.2 libstdc++ sort), 4-byte elements.
// sortSpuRegions_partial = partial_sort, sortSpuRegions_median = __median, sortSpuRegions_partition = __unguarded_partition.
typedef int ptrdiff_t;

template <typename _Iterator>
class __normal_iterator {
protected:
    _Iterator _M_current;
public:
    typedef int &reference;
    __normal_iterator() : _M_current(_Iterator()) {}
    explicit __normal_iterator(const _Iterator &__i) : _M_current(__i) {}
    reference operator*() const { return *_M_current; }
    __normal_iterator &operator++() { ++_M_current; return *this; }
    __normal_iterator operator+(const ptrdiff_t &__n) const { return __normal_iterator(_M_current + __n); }
    __normal_iterator operator-(const ptrdiff_t &__n) const { return __normal_iterator(_M_current - __n); }
    const _Iterator &base() const { return _M_current; }
};

template <typename _Iterator>
inline ptrdiff_t operator-(const __normal_iterator<_Iterator> &__lhs, const __normal_iterator<_Iterator> &__rhs)
{ return __lhs.base() - __rhs.base(); }

template <typename _Iterator>
inline bool operator!=(const __normal_iterator<_Iterator> &__lhs, const __normal_iterator<_Iterator> &__rhs)
{ return __lhs.base() != __rhs.base(); }

typedef int T;
typedef __normal_iterator<T *> Iter;
struct Cmp {};

extern "C" void sortSpuRegions_partial(Iter first, Iter middle, Iter last, Cmp comp);
extern "C" const T &sortSpuRegions_median(const T &a, const T &b, const T &c, Cmp comp);
extern "C" Iter sortSpuRegions_partition(Iter first, Iter last, T pivot, Cmp comp);

extern "C" void sortSpuRegions_introsort(Iter first, Iter last, int depth_limit, Cmp comp)
{
    while (last - first > 16) {
        if (depth_limit == 0) {
            sortSpuRegions_partial(first, last, last, comp);
            return;
        }
        --depth_limit;
        Iter cut = sortSpuRegions_partition(first, last,
                                 T(sortSpuRegions_median(*first, *(first + (last - first) / 2), *(last - 1), comp)), comp);
        sortSpuRegions_introsort(cut, last, depth_limit, comp);
        last = cut;
    }
}
