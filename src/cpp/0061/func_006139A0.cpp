// Reconstructed from retail iterator loop; functor call 0037E9B4.
template <typename _Iterator>
class __normal_iterator {
protected:
    _Iterator _M_current;
public:
    __normal_iterator() : _M_current(_Iterator()) {}
    explicit __normal_iterator(const _Iterator &__i) : _M_current(__i) {}
    __normal_iterator &operator++() { ++_M_current; return *this; }
    void *&operator*() const { return *_M_current; }
    const _Iterator &base() const { return _M_current; }
};

typedef __normal_iterator<void **> iterator;

inline bool operator!=(const iterator &a, const iterator &b) { return a.base() != b.base(); }

extern "C" int func_0037E9B4(void *p);

struct Fn {
    void operator()(void *p) { func_0037E9B4(p); }
};



extern "C" Fn func_006139A0(iterator first, iterator last, Fn f) {
    for (; first != last; ++first)
        f(*first);
    return f;
}
