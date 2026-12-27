// std_locale_Impl_M_install_facet: std::locale::_Impl::_M_install_facet(const locale::id *, facet *) (GCC 3.2 libstdc++ locale.cc
// shape, placeholder names). The next function, std_codecvt_char_construct_base, is a facet subclass constructor (facet(refs), then
// its vtable).
// vector_insertCopies_LocaleFacet = vector<facet *>::_M_fill_insert, std_locale_facet_M_add_reference / std_locale_facet_M_remove_reference = facet::_M_add_reference /
// _M_remove_reference, std_locale_facet_construct_base = facet::facet(size_t), D_0069E634 = locale::id::_S_highwater.
typedef unsigned int size_t;
typedef int ptrdiff_t;
extern "C" void *memmove(void *, const void *, size_t) throw();

struct Facet {
    explicit Facet(size_t __refs = 0) throw();
    virtual ~Facet();
    void _M_add_reference() throw();
    void _M_remove_reference() throw();
};

static inline int __exchange_and_add(int *__mem, int __val)
{
    int __result = *__mem;
    *__mem = __result + __val;
    return __result;
}

template <typename _Iterator>
class __normal_iterator {
protected:
    _Iterator _M_current;
public:
    __normal_iterator() : _M_current(_Iterator()) {}
    explicit __normal_iterator(const _Iterator &__i) : _M_current(__i) {}
    const _Iterator &base() const { return _M_current; }
    __normal_iterator operator+(const ptrdiff_t &__n) const { return __normal_iterator(_M_current + __n); }
};
template <typename _I>
inline ptrdiff_t operator-(const __normal_iterator<_I> &a, const __normal_iterator<_I> &b)
{ return a.base() - b.base(); }

template <typename _Tp>
inline _Tp *__copy(const _Tp *__first, const _Tp *__last, _Tp *__result)
{
    memmove(__result, __first, sizeof(_Tp) * (__last - __first));
    return __result + (__last - __first);
}
template <typename _Tp>
inline __normal_iterator<_Tp *> copy(__normal_iterator<_Tp *> __first, __normal_iterator<_Tp *> __last,
                                     __normal_iterator<_Tp *> __result)
{
    return __normal_iterator<_Tp *>(__copy(__first.base(), __last.base(), __result.base()));
}

template <class _Tp>
struct vector {
    typedef __normal_iterator<_Tp *> iterator;
    _Tp *_M_start;
    _Tp *_M_finish;
    _Tp *_M_end_of_storage;
    iterator begin() { return iterator(_M_start); }
    iterator end() { return iterator(_M_finish); }
    size_t size() { return size_t(end() - begin()); }
    _Tp &operator[](size_t __n) { return *(begin() + __n).base(); }
    void _M_fill_insert(iterator __pos, size_t __n, const _Tp &__x);
    iterator insert(iterator __pos, size_t __n, const _Tp &__x) { _M_fill_insert(__pos, __n, __x); }
    iterator erase(iterator __first, iterator __last)
    {
        iterator __i(copy(__last, end(), __first));
        _M_finish = _M_finish - (__last - __first);
        return __first;
    }
    void resize(size_t __new_size, const _Tp &__x)
    {
        if (__new_size < size())
            erase(begin() + __new_size, end());
        else
            insert(end(), __new_size - size(), __x);
    }
};

struct Id {
    size_t _M_index;
};
extern int D_0069E634; // locale::id::_S_highwater

struct Impl {
    int _M_references;
    vector<Facet *> *_M_facets;
};

extern "C" void std_locale_Impl_M_install_facet(Impl *self, Id *__idp, Facet *__fp)
{
    if (__fp) {
        size_t &__index = __idp->_M_index;
        if (!__index)
            __index = 1 + __exchange_and_add(&D_0069E634, 1);

        if (__index >= self->_M_facets->size())
            self->_M_facets->resize(__index + 1, 0);
        Facet *&__fpr = (*self->_M_facets)[__index];
        if (__fpr) {
            __fp->_M_add_reference();
            __fpr->_M_remove_reference();
            __fpr = __fp;
        } else {
            __fpr = __fp;
        }
    }
}

struct std_codecvt_char : Facet {
    explicit std_codecvt_char(size_t __refs = 0) throw();
    virtual void key();
};

std_codecvt_char::std_codecvt_char(size_t __refs) throw() : Facet(__refs) {}
