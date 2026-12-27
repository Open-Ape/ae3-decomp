typedef unsigned int size_t;
typedef int ptrdiff_t;
extern "C" {
void *malloc(size_t);
void free(void *);
void *memmove(void *, const void *, size_t);
void *malloc_alloc_oom_malloc(size_t);
}

template <typename T>
inline T *copy(const T *__first, const T *__last, T *__result) {
    memmove(__result, __first, sizeof(T) * (__last - __first));
    return __result + (__last - __first);
}
template <typename T>
inline T *copy_backward(const T *__first, const T *__last, T *__result) {
    const ptrdiff_t _Num = __last - __first;
    memmove(__result - _Num, __first, sizeof(T) * _Num);
    return __result - _Num;
}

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

template <class _Tp>
struct _Deque_iterator {
    typedef _Tp **_Map_pointer;
    _Tp *_M_cur;
    _Tp *_M_first;
    _Tp *_M_last;
    _Map_pointer _M_node;
};

template <class _Tp>
struct deque {
    typedef _Tp **_Map_pointer;
    typedef _Deque_iterator<_Tp> iterator;
    _Tp **_M_map;
    size_t _M_map_size;
    iterator _M_start;
    iterator _M_finish;
    _Tp **_M_allocate_map(size_t __n) { return simple_alloc<_Tp *>::allocate(__n); }
    void _M_deallocate_map(_Tp **__p, size_t __n) { simple_alloc<_Tp *>::deallocate(__p, __n); }
};

typedef int _Tp;
typedef _Tp **_Map_pointer;

template <class _Tp>
inline void _Destroy(_Tp *, _Tp *) {}

template <class _Tp>
static inline void _M_deallocate_node(_Tp *__p) { malloc_alloc::deallocate(__p, 128 * sizeof(_Tp)); }

template <class _Tp>
static inline void clear(deque<_Tp> *d)
{
    for (_Tp **__node = d->_M_start._M_node + 1; __node < d->_M_finish._M_node; ++__node) {
        _Destroy(*__node, *__node + 128);
        _M_deallocate_node(*__node);
    }
    if (d->_M_start._M_node != d->_M_finish._M_node) {
        _Destroy(d->_M_start._M_cur, d->_M_start._M_last);
        _Destroy(d->_M_finish._M_first, d->_M_finish._M_cur);
        _M_deallocate_node(d->_M_finish._M_first);
    } else
        _Destroy(d->_M_start._M_cur, d->_M_finish._M_cur);
    d->_M_finish = d->_M_start;
}

/* Empties the list of lines of a scroll console and frees all blocks but the first. */
extern "C" void deque_clear_ConsoleLine(deque<_Tp> *d)
{
    clear(d);
}
