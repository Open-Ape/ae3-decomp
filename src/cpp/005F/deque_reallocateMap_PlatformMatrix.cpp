typedef unsigned int size_t;
typedef int ptrdiff_t;
extern "C" {
void *malloc(size_t);
void *malloc_alloc_oom_malloc(int);
int deque_copyMapBackward_PlatformMatrix(int, int, int);
void free(void *);
void *memmove(void *, const void *, size_t);
}

template <typename T>
inline T *copy(const T *__first, const T *__last, T *__result) {
    memmove(__result, __first, sizeof(T) * (__last - __first));
    return __result + (__last - __first);
}
struct malloc_alloc {
    static void *allocate(size_t __n) {
        void *__result = malloc(__n);
        if (!__result) __result = malloc_alloc_oom_malloc(__n);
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

/* Makes room for more blocks in the map of the list of last matrices, by moving or by enlarging it. */
extern "C" void deque_reallocateMap_PlatformMatrix(deque<_Tp> *const d, size_t __nodes_to_add, bool __add_at_front) {
    const size_t &__map_size = d->_M_map_size;
    size_t __old_num_nodes = d->_M_finish._M_node - d->_M_start._M_node + 1;
    size_t __new_num_nodes = __old_num_nodes + __nodes_to_add;

    _Map_pointer __new_nstart;
    if (__map_size > 2 * __new_num_nodes) {
        __new_nstart = d->_M_map + (d->_M_map_size - __new_num_nodes) / 2 + (__add_at_front ? __nodes_to_add : 0);
        if (__new_nstart < d->_M_start._M_node)
            copy(d->_M_start._M_node, d->_M_finish._M_node + 1, __new_nstart);
        else
            deque_copyMapBackward_PlatformMatrix((int)d->_M_start._M_node, (int)(d->_M_finish._M_node + 1), (int)(__new_nstart + __old_num_nodes));
    } else {
        const size_t *__p = &__map_size;
        if (*__p < __nodes_to_add) __p = &__nodes_to_add;
        size_t __new_map_size = d->_M_map_size + *__p + 2;

        _Map_pointer __new_map = d->_M_allocate_map(__new_map_size);
        __new_nstart = __new_map + (__new_map_size - __new_num_nodes) / 2 + (__add_at_front ? __nodes_to_add : 0);
        copy(d->_M_start._M_node, d->_M_finish._M_node + 1, __new_nstart);
        d->_M_deallocate_map(d->_M_map, d->_M_map_size);

        d->_M_map = __new_map;
        d->_M_map_size = __new_map_size;
    }

    d->_M_start._M_node = __new_nstart;
    d->_M_start._M_first = *__new_nstart;
    d->_M_start._M_last = d->_M_start._M_first + 128;
    d->_M_finish._M_node = __new_nstart + __old_num_nodes - 1;
    d->_M_finish._M_first = *d->_M_finish._M_node;
    d->_M_finish._M_last = d->_M_finish._M_first + 128;
}
