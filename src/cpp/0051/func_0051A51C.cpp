// Reconstructed container operation with placeholder class and field names.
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

extern "C" void func_005B89A0(Iter first, Iter last, Cmp comp);
extern "C" void func_0051BEB8(Iter last, T val, Cmp comp);

static inline void unguarded_insertion_sort(Iter first, Iter last, Cmp comp)
{
    for (Iter i = first; i != last; ++i)
        func_0051BEB8(i, T(*i), comp);
}
extern "C" void func_0051BE00(Iter first, Iter last, Cmp comp);
extern "C" void func_0051BEB8(Iter last, T val, Cmp comp);


extern "C" void func_0051A51C(Iter first, Iter last, Cmp comp)
{
    if (last - first > 16) {
        func_0051BE00(first, first + 16, comp);
        unguarded_insertion_sort(first + 16, last, comp);
    } else
        func_0051BE00(first, last, comp);
}
