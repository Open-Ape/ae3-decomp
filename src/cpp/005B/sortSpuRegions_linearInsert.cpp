// std::__unguarded_linear_insert<vector<T *>::iterator, T *, Compare> (GCC 3.2 libstdc++ sort).
// Called from sortSpuRegions_finish (__final_insertion_sort) and sortSpuRegions_insertion (__insertion_sort).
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
    __normal_iterator &operator--() { --_M_current; return *this; }
    const _Iterator &base() const { return _M_current; }
};

typedef __normal_iterator<T *> Iter;
struct Cmp {
    bool operator()(const T a, const T b) const { return a->key < b->key; }
};

extern "C" void sortSpuRegions_linearInsert(Iter __last, T __val, Cmp __comp)
{
    Iter __next = __last;
    --__next;
    while (__comp(__val, *__next)) {
        *__last = *__next;
        __last = __next;
        --__next;
    }
    *__last = __val;
}
