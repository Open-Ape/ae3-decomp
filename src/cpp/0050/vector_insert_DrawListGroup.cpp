// std::vector<T>::_M_insert_aux(iterator, const T &) (GCC 3.2 libstdc++ shape),
// T = { std::vector<s32> v; s32 c; f32 f; s32 e; } (24 bytes).
// vector_construct_base_DrawListTexture = _Vector_base<s32>(n, a), allocator_destruct_DrawListTexture = ~allocator, vector_destruct_base_DrawListTexture = ~_Vector_base<s32>,
// vector_assign_DrawListTexture = vector<s32>::operator=, vector_copyBackward_DrawListGroup = copy_backward for T, vector_uninitializedCopy_DrawListGroup =
// __uninitialized_copy_aux for T, vector_destroy_DrawListGroup = ~T (out of line).
// Retail reads *(finish - 1) relative to finish in the first copy; that copy is written out member by member.
#include "common.h"
typedef unsigned int size_t;
typedef int ptrdiff_t;
extern "C" {
void *malloc(size_t);
void free(void *);
void *memmove(void *, const void *, size_t);
void *malloc_alloc_oom_malloc(size_t);
}
inline void *operator new(size_t, void *p) throw() { return p; }

struct __false_type {};
struct Alloc;
extern "C" void allocator_destruct_DrawListTexture(Alloc *a) throw();
struct Alloc { Alloc() {} Alloc(const Alloc &) {} ~Alloc() { allocator_destruct_DrawListTexture(this); } };
struct Inner;
extern "C" {
void vector_construct_base_DrawListTexture(Inner *base, size_t n, const Alloc *a) throw();
void vector_destruct_base_DrawListTexture(Inner *base) throw();
Inner *vector_assign_DrawListTexture(Inner *self, const Inner *o) throw();
}
inline s32 *uninitialized_copy(const s32 *__first, const s32 *__last, s32 *__result) {
    memmove(__result, __first, sizeof(s32) * (__last - __first));
    return __result + (__last - __first);
}
struct Inner {
    s32 *_M_start;
    s32 *_M_finish;
    s32 *_M_end_of_storage;
    size_t size() const { return size_t(_M_finish - _M_start); }
    Alloc get_allocator() const { return Alloc(); }
    void base(size_t __n, const Alloc &__a) { vector_construct_base_DrawListTexture(this, __n, &__a); }
    Inner(const Inner &__x) {
        base(__x.size(), __x.get_allocator());
        _M_finish = uninitialized_copy(__x._M_start, __x._M_finish, _M_start);
    }
    Inner &operator=(const Inner &o) { return *vector_assign_DrawListTexture(this, &o); }
    ~Inner() { vector_destruct_base_DrawListTexture(this); }
};
struct T { Inner v; s32 c; f32 f; s32 e; };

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
extern "C" iterator vector_uninitializedCopy_DrawListGroup(iterator first, iterator last, iterator result, __false_type) throw();
extern "C" iterator vector_copyBackward_DrawListGroup(iterator first, iterator last, iterator result, __false_type) throw();
extern "C" void vector_destroy_DrawListGroup(T *p) throw();

inline void _Destroy(T *__p) { vector_destroy_DrawListGroup(__p); }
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

extern "C" void vector_insert_DrawListGroup(vector *v, iterator __position, const T &__x) {
    if (v->_M_finish != v->_M_end_of_storage) {
        T *__p = v->_M_finish;
        if (__p) {
            __p->v.base(size_t(__p[-1].v._M_finish - __p[-1].v._M_start), Alloc());
            __p->v._M_finish = uninitialized_copy(__p[-1].v._M_start, __p[-1].v._M_finish, __p->v._M_start);
            __p->c = __p[-1].c;
            __p->f = __p[-1].f;
            __p->e = __p[-1].e;
        }
        ++v->_M_finish;
        T __x_copy = __x;
        vector_copyBackward_DrawListGroup(__position, iterator(v->_M_finish - 2), iterator(v->_M_finish - 1), __false_type());
        *__position.base() = __x_copy;
    } else {
        const size_t __old_size = v->size();
        const size_t __len = __old_size != 0 ? 2 * __old_size : 1;
        iterator __new_start(v->_M_allocate(__len));
        iterator __new_finish(__new_start);
        try {
            __new_finish = vector_uninitializedCopy_DrawListGroup(iterator(v->_M_start), __position, __new_start, __false_type());
            _Construct(__new_finish.base(), __x);
            ++__new_finish;
            __new_finish = vector_uninitializedCopy_DrawListGroup(__position, iterator(v->_M_finish), __new_finish, __false_type());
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
