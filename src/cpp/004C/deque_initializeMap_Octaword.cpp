// deque_initializeMap_Octaword: std::deque<T>::_M_initialize_map(size_t) (GCC 3.2 libstdc++ shape), 32-byte elements: 16 per node.
typedef unsigned int size_t;
extern "C" {
void *malloc(size_t);
void *malloc_alloc_oom_malloc(size_t);
}

template <class _Tp>
inline const _Tp &max(const _Tp &__a, const _Tp &__b) {
    if (__a < __b) return __b;
    return __a;
}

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

template <class _Tp>
struct _Deque_iterator {
    typedef _Tp **_Map_pointer;
    _Tp *_M_cur;
    _Tp *_M_first;
    _Tp *_M_last;
    _Map_pointer _M_node;
    void _M_set_node(_Map_pointer __new_node) {
        _M_node = __new_node;
        _M_first = *__new_node;
        _M_last = _M_first + 16;
    }
};

template <class _Tp>
struct deque;

struct Elem { int w[8]; };
typedef Elem _Tp;
typedef _Tp **_Map_pointer;

extern "C" void deque_createNodes_Octaword(deque<_Tp> *, _Map_pointer, _Map_pointer);

template <class _Tp>
struct deque {
    typedef _Deque_iterator<_Tp> iterator;
    _Tp **_M_map;
    size_t _M_map_size;
    iterator _M_start;
    iterator _M_finish;
    _Tp **_M_allocate_map(size_t __n) { return simple_alloc<_Tp *>::allocate(__n); }
};

extern "C" void deque_initializeMap_Octaword(deque<_Tp> *d, size_t __num_elements) {
    size_t __num_nodes = __num_elements / 16 + 1;
    d->_M_map_size = max((size_t)8, __num_nodes + 2);
    d->_M_map = d->_M_allocate_map(d->_M_map_size);
    _Map_pointer __nstart = d->_M_map + (d->_M_map_size - __num_nodes) / 2;
    _Map_pointer __nfinish = __nstart + __num_nodes;
    deque_createNodes_Octaword(d, __nstart, __nfinish);
    d->_M_start._M_node = __nstart;
    d->_M_start._M_first = *__nstart;
    d->_M_start._M_last = d->_M_start._M_first + 16;
    d->_M_finish._M_node = __nfinish - 1;
    d->_M_finish._M_first = *(__nfinish - 1);
    d->_M_finish._M_last = d->_M_finish._M_first + 16;
    d->_M_start._M_cur = d->_M_start._M_first;
    d->_M_finish._M_cur = d->_M_finish._M_first + __num_elements % 16;
}
