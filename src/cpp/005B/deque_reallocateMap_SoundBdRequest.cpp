// _ZNSt5dequeISsSaISsEE17_M_reallocate_mapEjb: std::deque<T>::_M_reallocate_map(size_t, bool) (GCC 3.2 libstdc++ shape, malloc_alloc + simple_alloc,
// 512-byte node buffers). Two hand-written spots differ from the library text: _M_set_node is spelled out (the
// inlined iterator `this` would stay in a register) and max(_M_map_size, n) is a pointer select on &_M_map_size
// taken at function entry (retail keeps that address in $t2 from the first block).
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


extern "C" void deque_reallocateMap_SoundBdRequest(deque<_Tp> *const d, size_t __nodes_to_add, bool __add_at_front) {
    const size_t &__map_size = d->_M_map_size;
    size_t __old_num_nodes = d->_M_finish._M_node - d->_M_start._M_node + 1;
    size_t __new_num_nodes = __old_num_nodes + __nodes_to_add;

    _Map_pointer __new_nstart;
    if (__map_size > 2 * __new_num_nodes) {
        __new_nstart = d->_M_map + (d->_M_map_size - __new_num_nodes) / 2 + (__add_at_front ? __nodes_to_add : 0);
        if (__new_nstart < d->_M_start._M_node)
            copy(d->_M_start._M_node, d->_M_finish._M_node + 1, __new_nstart);
        else
            copy_backward(d->_M_start._M_node, d->_M_finish._M_node + 1, __new_nstart + __old_num_nodes);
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
