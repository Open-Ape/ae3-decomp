// std::vector<T>::_M_fill_insert(iterator pos, size_type n, const T &x) (GCC 3.2 libstdc++ shape) for a 4-byte
// POD element (copies are memmove). vector_size_LocaleFacet = size(), std_uninitializedFillN_LocaleFacet = uninitialized_fill_n(T *, n, x),
// std_uninitializedFillN_LocaleFacetIterator = uninitialized_fill_n(iterator, n, x), std_fill_LocaleFacetIterator = fill(iterator, iterator, x).
#include "common.h"
typedef unsigned int size_t;
typedef int ptrdiff_t;
extern "C" {
void *malloc(size_t);
void free(void *);
void *malloc_alloc_oom_malloc(size_t);
void *memmove(void *, const void *, size_t);
}

typedef int T;

template <typename _Iterator>
class __normal_iterator {
protected:
    _Iterator _M_current;
public:
    __normal_iterator() : _M_current(_Iterator()) {}
    explicit __normal_iterator(const _Iterator &__i) : _M_current(__i) {}
    const _Iterator &base() const { return _M_current; }
    __normal_iterator operator+(const ptrdiff_t &__n) const { return __normal_iterator(_M_current + __n); }
    __normal_iterator operator-(const ptrdiff_t &__n) const { return __normal_iterator(_M_current - __n); }
};
template <typename _I>
inline ptrdiff_t operator-(const __normal_iterator<_I> &a, const __normal_iterator<_I> &b) { return a.base() - b.base(); }

typedef __normal_iterator<T *> iterator;

template <class _Tp>
inline const _Tp &max(const _Tp &__a, const _Tp &__b) {
    if (__a < __b) return __b;
    return __a;
}

inline T *__copy_trivial(const T *__first, const T *__last, T *__result) {
    memmove(__result, __first, sizeof(T) * (__last - __first));
    return __result + (__last - __first);
}
inline T *__copy_backward_trivial(const T *__first, const T *__last, T *__result) {
    const ptrdiff_t _Num = __last - __first;
    memmove(__result - _Num, __first, sizeof(T) * _Num);
    return __result - _Num;
}
inline T *uninitialized_copy(T *__first, T *__last, T *__result) { return __copy_trivial(__first, __last, __result); }
inline iterator uninitialized_copy(iterator __first, iterator __last, iterator __result) {
    return iterator(__copy_trivial(__first.base(), __last.base(), __result.base()));
}
inline iterator copy_backward(iterator __first, iterator __last, iterator __result) {
    return iterator(__copy_backward_trivial(__first.base(), __last.base(), __result.base()));
}

extern "C" T *std_uninitializedFillN_LocaleFacet(T *first, size_t n, const T &x);
extern "C" iterator std_uninitializedFillN_LocaleFacetIterator(iterator first, size_t n, const T &x);
extern "C" void std_fill_LocaleFacetIterator(iterator first, iterator last, const T &x);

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

struct vector;
extern "C" size_t vector_size_LocaleFacet(const vector *v);

struct vector {
    T *_M_start;
    T *_M_finish;
    T *_M_end_of_storage;
    T *_M_allocate(size_t __n) { return simple_alloc<T>::allocate(__n); }
    void _M_deallocate(T *__p, size_t __n) { simple_alloc<T>::deallocate(__p, __n); }
    size_t size() const { return vector_size_LocaleFacet(this); }
    iterator begin() { return iterator(_M_start); }
    iterator end() { return iterator(_M_finish); }
};

extern "C" void vector_insertCopies_LocaleFacet(vector *v, iterator __position, size_t __n, const T &__x)
{
    if (__n != 0) {
        if (size_t(v->_M_end_of_storage - v->_M_finish) >= __n) {
            T __x_copy = __x;
            const size_t __elems_after = v->end() - __position;
            iterator __old_finish(v->_M_finish);
            if (__elems_after > __n) {
                uninitialized_copy(v->_M_finish - __n, v->_M_finish, v->_M_finish);
                v->_M_finish += __n;
                copy_backward(__position, __old_finish - __n, __old_finish);
                std_fill_LocaleFacetIterator(__position, __position + __n, __x_copy);
            } else {
                std_uninitializedFillN_LocaleFacet(v->_M_finish, __n - __elems_after, __x_copy);
                v->_M_finish += __n - __elems_after;
                uninitialized_copy(__position, __old_finish, iterator(v->_M_finish));
                v->_M_finish += __elems_after;
                std_fill_LocaleFacetIterator(__position, __old_finish, __x_copy);
            }
        } else {
            const size_t __old_size = v->size();
            const size_t __len = __old_size + max(__old_size, __n);
            iterator __new_start(v->_M_allocate(__len));
            iterator __new_finish(__new_start);
            try {
                __new_finish = uninitialized_copy(v->begin(), __position, __new_start);
                __new_finish = std_uninitializedFillN_LocaleFacetIterator(__new_finish, __n, __x);
                __new_finish = uninitialized_copy(__position, v->end(), __new_finish);
            } catch (...) {
                v->_M_deallocate(__new_start.base(), __len);
                throw;
            }
            v->_M_deallocate(v->_M_start, v->_M_end_of_storage - v->_M_start);
            v->_M_start = __new_start.base();
            v->_M_finish = __new_finish.base();
            v->_M_end_of_storage = __new_start.base() + __len;
        }
    }
}
