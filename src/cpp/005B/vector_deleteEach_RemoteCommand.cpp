// scriptFunctions_deleteEach: std::for_each(first, last, f) over a std::vector<T*> (GCC 3.2 libstdc++ shape); the functor
// makes a null-checked virtual call (vtable slot 2) on each element. Placeholder names.
struct Obj {
    virtual void v0();
    virtual void v1();
    virtual void v2();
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
    Obj *&operator*() const { return *_M_current; }
};
template <typename _I>
inline bool operator!=(const __normal_iterator<_I> &a, const __normal_iterator<_I> &b) { return a.base() != b.base(); }

typedef __normal_iterator<Obj **> iterator;

struct Fn {
    int dummy;
    void operator()(Obj *o) const { if (o) o->v2(); }
};



extern "C" Fn vector_deleteEach_RemoteCommand(iterator __first, iterator __last, Fn __f) {
    for (; __first != __last; ++__first)
        __f(*__first);
    return __f;
}
