// std::vector<T*>::operator=(const vector &) (GCC 3.2 libstdc++ shape, malloc_alloc + simple_alloc);
// vector_allocateAndCopy_DrawListTexture is the out-of-line _M_allocate_and_copy.
typedef unsigned int size_t;
typedef int ptrdiff_t;
extern "C" {
void free(void *);
void *memmove(void *, const void *, size_t);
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

struct malloc_alloc {
    static void deallocate(void *__p, size_t) { free(__p); }
};
template <class _Tp>
struct simple_alloc {
    static void deallocate(_Tp *__p, size_t __n) { if (0 != __n) malloc_alloc::deallocate(__p, __n * sizeof(_Tp)); }
};

typedef void *_Tp;
struct vector;
extern "C" _Tp *vector_allocateAndCopy_DrawListTexture(vector *v, size_t __n, __normal_iterator<const _Tp *> __first,
                              __normal_iterator<const _Tp *> __last);

struct vector {
    typedef __normal_iterator<_Tp *> iterator;
    typedef __normal_iterator<const _Tp *> const_iterator;
    _Tp *_M_start;
    _Tp *_M_finish;
    _Tp *_M_end_of_storage;
    iterator begin() { return iterator(_M_start); }
    const_iterator begin() const { return const_iterator(_M_start); }
    const_iterator end() const { return const_iterator(_M_finish); }
    size_t size() const { return size_t(end().base() - begin().base()); }
    size_t capacity() const { return size_t(_M_end_of_storage - begin().base()); }
    void _M_deallocate(_Tp *__p, size_t __n) { simple_alloc<_Tp>::deallocate(__p, __n); }
};

template <typename T>
inline const T *__copy_c(const T *__first, const T *__last, T *__result) {
    memmove(__result, __first, sizeof(T) * (__last - __first));
    return __result + (__last - __first);
}

extern "C" vector *vector_assign_DrawListTexture(vector *v, const vector *__x) {
    if (__x != v) {
        const size_t __xlen = __x->size();
        if (__xlen > v->capacity()) {
            _Tp *__tmp = vector_allocateAndCopy_DrawListTexture(v, __xlen, __x->begin(), __x->end());
            v->_M_deallocate(v->_M_start, v->_M_end_of_storage - v->_M_start);
            v->_M_start = __tmp;
            v->_M_end_of_storage = v->_M_start + __xlen;
        } else if (v->size() >= __xlen) {
            __copy_c(__x->begin().base(), __x->end().base(), v->_M_start);
        } else {
            __copy_c(__x->begin().base(), (__x->begin() + v->size()).base(), v->_M_start);
            __copy_c((__x->begin() + v->size()).base(), __x->end().base(), v->_M_finish);
        }
        v->_M_finish = v->_M_start + __xlen;
    }
    return v;
}
