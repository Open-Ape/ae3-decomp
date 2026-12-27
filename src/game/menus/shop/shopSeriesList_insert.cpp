/*
 * std::vector<ShopSeries>::_M_insert_aux: puts a series in front of a place of the list; push_back calls it when the memory is
 * full. Then the list gets twice the room. It is written out as in the library of GCC 3.2, because retail makes the vector in
 * the new series out of line in two of three places: Inner2 and T2 are the third one, where it is built in.
 * U is ShopStockItem, T is ShopSeries (shop.h).
 */
#include "common.h"
typedef unsigned int size_t;
typedef int ptrdiff_t;
extern "C" {
void *malloc(size_t);
void free(void *);
void *malloc_alloc_oom_malloc(size_t);
void *malloc_alloc_allocate(size_t) throw();
}
inline void *operator new(size_t, void *p) throw() { return p; }
inline void *operator new(size_t, void *p, int) { return p; }

struct __false_type {};
struct U { s32 w[11]; };
struct Alloc;
extern "C" void shopItemAllocator_destruct(Alloc *a) throw();
struct Alloc { Alloc() {} Alloc(const Alloc &) {} ~Alloc() { shopItemAllocator_destruct(this); } };
extern "C" {
void shopItemStorage_construct(void *base, const Alloc *a) throw();
void shopItemVector_construct_base(void *base, size_t n, const Alloc *a) throw();
void shopItemVector_destruct_base(void *base) throw();
U *shopItems_copyConstRange(U *first, U *last, U *result, __false_type) throw();
void shopItems_destroyRange(U *first, U *last, __false_type) throw();
void shopItems_assign(void *self, const void *o) throw();
}

struct Base2 {
    U *_M_start;
    U *_M_finish;
    U *_M_end_of_storage;
    U *_M_allocate(size_t __n) { return 0 == __n ? 0 : (U *)malloc_alloc_allocate(__n * sizeof(U)); }
    Base2(size_t __n, const Alloc &__a) {
        shopItemStorage_construct(this, &__a);
        _M_start = _M_allocate(__n);
        _M_finish = _M_start;
        _M_end_of_storage = _M_start + __n;
    }
};
struct Inner2 : Base2 {
    Inner2(const Inner2 &__x, size_t __n) : Base2(__n, Alloc()) {
        _M_finish = shopItems_copyConstRange(__x._M_start, __x._M_finish, _M_start, __false_type());
    }
};
struct T2 {
    s32 key;
    Inner2 v;
};
inline void vector_base(void *__b, size_t __n, const Alloc &__a) { shopItemVector_construct_base(__b, __n, &__a); }
struct T {
    s32 key;
    U *_M_start;
    U *_M_finish;
    U *_M_end_of_storage;
    T(const T &__x) : key(__x.key) {
        vector_base(&_M_start, size_t(__x._M_finish - __x._M_start), Alloc());
        _M_finish = shopItems_copyConstRange(__x._M_start, __x._M_finish, _M_start, __false_type());
    }
    T &operator=(const T &__x) {
        key = __x.key;
        shopItems_assign(&_M_start, &__x._M_start);
        return *this;
    }
    ~T() {
        shopItems_destroyRange(_M_start, _M_finish, __false_type());
        shopItemVector_destruct_base(&_M_start);
    }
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
    T &operator*() const { return *_M_current; }
};
template <typename _I>
inline ptrdiff_t operator-(const __normal_iterator<_I> &a, const __normal_iterator<_I> &b) { return a.base() - b.base(); }
template <typename _I>
inline bool operator!=(const __normal_iterator<_I> &a, const __normal_iterator<_I> &b) { return a.base() != b.base(); }

typedef __normal_iterator<T *> iterator;
extern "C" iterator shopSeriesList_copyRange(iterator first, iterator last, iterator result, __false_type) throw();
extern "C" void ShopSeries_destroy(T *p) throw();

inline T *__copy_backward(T *__first, T *__last, T *__result) {
    for (ptrdiff_t __n = __last - __first; __n > 0; --__n)
        *--__result = *--__last;
    return __result;
}
inline iterator copy_backward(iterator __first, iterator __last, iterator __result) {
    return iterator(__copy_backward(__first.base(), __last.base(), __result.base()));
}
inline void _Destroy(T *__p) { ShopSeries_destroy(__p); }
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
    T *_M_start;
    T *_M_finish;
    T *_M_end_of_storage;
    T *_M_allocate(size_t __n) { return simple_alloc<T>::allocate(__n); }
    void _M_deallocate(T *__p, size_t __n) { simple_alloc<T>::deallocate(__p, __n); }
    size_t size() const { return size_t(_M_finish - _M_start); }
    iterator begin() { return iterator(_M_start); }
    iterator end() { return iterator(_M_finish); }
};

extern "C" void shopSeriesList_insert(vector *v, iterator __position, const T &__x) {
    if (v->_M_finish != v->_M_end_of_storage) {
        T2 *__p = (T2 *)v->_M_finish;
        if (__p) {
            __p->key = __p[-1].key;
            new ((void *)&__p->v, 0) Inner2(__p[-1].v, size_t(__p[-1].v._M_finish - __p[-1].v._M_start));
        }
        ++v->_M_finish;
        T __x_copy = __x;
        copy_backward(__position, iterator(v->_M_finish - 2), iterator(v->_M_finish - 1));
        *__position.base() = __x_copy;
    } else {
        const size_t __old_size = v->size();
        const size_t __len = __old_size != 0 ? 2 * __old_size : 1;
        iterator __new_start(v->_M_allocate(__len));
        iterator __new_finish(__new_start);
        /* The library has try and catch here; without exceptions they become these two. */
        if (true) {
            __new_finish = shopSeriesList_copyRange(iterator(v->_M_start), __position, __new_start, __false_type());
            _Construct(__new_finish.base(), __x);
            ++__new_finish;
            __new_finish = shopSeriesList_copyRange(__position, iterator(v->_M_finish), __new_finish, __false_type());
        }
        if (false) {
            _Destroy(__new_start, __new_finish);
            v->_M_deallocate(__new_start.base(), __len);
        }
        _Destroy(v->begin(), v->end());
        v->_M_deallocate(v->_M_start, v->_M_end_of_storage - v->_M_start);
        v->_M_start = __new_start.base();
        v->_M_finish = __new_finish.base();
        v->_M_end_of_storage = __new_start.base() + __len;
    }
}
