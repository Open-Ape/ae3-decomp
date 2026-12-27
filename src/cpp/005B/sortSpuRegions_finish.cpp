// std::__final_insertion_sort<vector<T>::iterator, Compare> (GCC 3.2 libstdc++ sort), 4-byte elements.
// sortSpuRegions_insertion = __insertion_sort, sortSpuRegions_linearInsert = __unguarded_linear_insert.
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

extern "C" void sortSpuRegions_insertion(Iter first, Iter last, Cmp comp);
extern "C" void sortSpuRegions_linearInsert(Iter last, T val, Cmp comp);

static inline void unguarded_insertion_sort(Iter first, Iter last, Cmp comp)
{
    for (Iter i = first; i != last; ++i)
        sortSpuRegions_linearInsert(i, T(*i), comp);
}

extern "C" void sortSpuRegions_finish(Iter first, Iter last, Cmp comp)
{
    if (last - first > 16) {
        sortSpuRegions_insertion(first, first + 16, comp);
        unguarded_insertion_sort(first + 16, last, comp);
    } else
        sortSpuRegions_insertion(first, last, comp);
}
