#include "common.h"
typedef unsigned int size_t;
typedef int ptrdiff_t;
extern "C" {
void *malloc(size_t);
void vector_free_ForceFlake(void *, size_t);
void *malloc_alloc_oom_malloc(size_t);
}
inline void *operator new(size_t, void *p) throw() { return p; }

struct T {
    u128 a, b;
    ~T() {}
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

typedef __normal_iterator<T *> iterator;
struct __false_type {};
struct random_access_iterator_tag {};
extern "C" T *vector_uninitializedCopy_ForceFlake(iterator first, iterator last, T *result, __false_type) throw();
extern "C" T *vector_copyBackward_ForceFlake(T *first, T *last, T *result, random_access_iterator_tag) throw();
extern "C" void vector_destroyRange_ForceFlake(iterator first, iterator last, __false_type) throw();

inline iterator copy_backward(iterator __first, iterator __last, iterator __result) {
    return iterator(vector_copyBackward_ForceFlake(__first.base(), __last.base(), __result.base(), random_access_iterator_tag()));
}
inline void _Destroy(iterator __first, iterator __last) { vector_destroyRange_ForceFlake(__first, __last, __false_type()); }
template <class _T1, class _T2>
inline void _Construct(_T1 *__p, const _T2 &__value) { new ((void *)__p) _T1(__value); }

struct malloc_alloc {
    static void *allocate(size_t __n) {
        void *__result = malloc(__n);
        if (0 == __result) __result = malloc_alloc_oom_malloc(__n);
        return __result;
    }
};
template <class _Tp>
struct simple_alloc {
    static _Tp *allocate(size_t __n) { return 0 == __n ? 0 : (_Tp *)malloc_alloc::allocate(__n * sizeof(_Tp)); }
};

struct vector {
    T *_M_start;
    T *_M_finish;
    T *_M_end_of_storage;
    T *_M_allocate(size_t __n) { return simple_alloc<T>::allocate(__n); }
    void _M_deallocate(T *__p, size_t __n) { vector_free_ForceFlake(__p, __n); }
    size_t size() const { return size_t(_M_finish - _M_start); }
    iterator begin() { return iterator(_M_start); }
    iterator end() { return iterator(_M_finish); }
};

/* Inserts a flake into the list and doubles the storage when it is full. */
extern "C" void vector_insert_ForceFlake(vector *v, iterator __position, const T &__x) {
    if (v->_M_finish != v->_M_end_of_storage) {
        new (v->_M_finish) T(v->_M_finish[-1]);
        ++v->_M_finish;
        T __x_copy = __x;
        copy_backward(__position, iterator(v->_M_finish - 2), iterator(v->_M_finish - 1));
        *__position.base() = __x_copy;
    } else {
        const size_t __old_size = v->size();
        const size_t __len = __old_size != 0 ? 2 * __old_size : 1;
        iterator __new_start(v->_M_allocate(__len));
        iterator __new_finish(__new_start);
        try {
            __new_finish = iterator(vector_uninitializedCopy_ForceFlake(iterator(v->_M_start), __position, __new_start.base(), __false_type()));
            _Construct(__new_finish.base(), __x);
            ++__new_finish;
            __new_finish = iterator(vector_uninitializedCopy_ForceFlake(__position, iterator(v->_M_finish), __new_finish.base(), __false_type()));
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
