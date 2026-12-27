// std::vector<T>::_M_insert_aux(iterator, const T &) (GCC 3.2 libstdc++ shape), T = 8-byte plain struct (GCC 3.2
// __type_traits default to __false_type, so the empty _Destroy loop stays) FontPageVector_copyNew =
// __uninitialized_copy_aux(first, last, result, __false_type). The first construct goes through a local pointer and
// __p[-1]: retail addresses the copy source as -8/-4 off _M_finish, not a shared finish-8 register.
typedef unsigned int size_t;
typedef int ptrdiff_t;
extern "C" {
void *malloc(size_t);
void free(void *);
void *malloc_alloc_oom_malloc(size_t);
}
inline void *operator new(size_t, void *p) throw() { return p; }

struct Elem {
    int a;
    int b;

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
    __normal_iterator &operator--() { --_M_current; return *this; }
    Elem &operator*() const { return *_M_current; }
};
template <typename _I>
inline ptrdiff_t operator-(const __normal_iterator<_I> &a, const __normal_iterator<_I> &b) { return a.base() - b.base(); }
template <typename _I>
inline bool operator!=(const __normal_iterator<_I> &a, const __normal_iterator<_I> &b) { return a.base() != b.base(); }

typedef __normal_iterator<Elem *> iterator;
struct __false_type {};
extern "C" iterator FontPageVector_copyNew(iterator first, iterator last, iterator result, __false_type) throw();

inline Elem *__copy_backward(Elem *__first, Elem *__last, Elem *__result) {
    for (ptrdiff_t __n = __last - __first; __n > 0; --__n)
        *--__result = *--__last;
    return __result;
}
inline iterator copy_backward(iterator __first, iterator __last, iterator __result) {
    return iterator(__copy_backward(__first.base(), __last.base(), __result.base()));
}
inline void _Destroy(Elem *__p) { __p->~Elem(); }
inline void __destroy_aux(iterator __first, iterator __last, __false_type) {
    for (; __first != __last; ++__first)
        _Destroy(&*__first);
}
inline void _Destroy(iterator __first, iterator __last) { __destroy_aux(__first, __last, __false_type()); }
template <class _T1, class _T2>
inline void _Construct(_T1 *__p, const _T2 &__value) { new ((void *)__p) _T1(__value); }

struct malloc_alloc {
    static void *allocate(size_t __n) {
        void *__result = malloc(__n);
        if (0 == __result) __result = malloc_alloc_oom_malloc(__n);
        return __result;
    }
    static void deallocate(void *__p, size_t) { free(__p); }
};
template <class _Tp>
struct simple_alloc {
    static _Tp *allocate(size_t __n) { return 0 == __n ? 0 : (_Tp *)malloc_alloc::allocate(__n * sizeof(_Tp)); }
    static void deallocate(_Tp *__p, size_t __n) { if (0 != __n) malloc_alloc::deallocate(__p, __n * sizeof(_Tp)); }
};

struct vector {
    Elem *_M_start;
    Elem *_M_finish;
    Elem *_M_end_of_storage;
    Elem *_M_allocate(size_t __n) { return simple_alloc<Elem>::allocate(__n); }
    void _M_deallocate(Elem *__p, size_t __n) { simple_alloc<Elem>::deallocate(__p, __n); }
    size_t size() const { return size_t(_M_finish - _M_start); }
    iterator begin() { return iterator(_M_start); }
    iterator end() { return iterator(_M_finish); }
};

extern "C" void FontPageVector_insert(vector *v, iterator __position, const Elem &__x) {
    if (v->_M_finish != v->_M_end_of_storage) {
        { Elem *__p = v->_M_finish; new (__p) Elem(__p[-1]); }
        ++v->_M_finish;
        Elem __x_copy = __x;
        copy_backward(__position, iterator(v->_M_finish - 2), iterator(v->_M_finish - 1));
        *__position.base() = __x_copy;
    } else {
        const size_t __old_size = v->size();
        const size_t __len = __old_size != 0 ? 2 * __old_size : 1;
        iterator __new_start(v->_M_allocate(__len));
        iterator __new_finish(__new_start);
        try {
            __new_finish = FontPageVector_copyNew(iterator(v->_M_start), __position, __new_start, __false_type());
            _Construct(__new_finish.base(), __x);
            ++__new_finish;
            __new_finish = FontPageVector_copyNew(__position, iterator(v->_M_finish), __new_finish, __false_type());
        } catch (...) {
            _Destroy(__new_start, __new_finish);
            v->_M_deallocate(__new_start.base(), __len);
            throw;
        }
        _Destroy(v->begin(), v->end());
        v->_M_deallocate(v->_M_start, v->_M_end_of_storage - v->_M_start);
        v->_M_start = __new_start.base();
        v->_M_finish = __new_finish.base();
        v->_M_end_of_storage = __new_start.base() + __len;
    }
}
