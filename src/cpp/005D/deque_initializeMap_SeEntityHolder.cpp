// _ZNSt11_Deque_baseISsSaISsEE17_M_initialize_mapEj: std::deque<T>::_M_initialize_map(size_t) (GCC 3.2 libstdc++ shape, malloc_alloc + simple_alloc,
// 512-byte node buffers, 4-byte elements: 128 per node). _M_set_node is the out-of-line _ZNSt15_Deque_iteratorISsRSsPSsE11_M_set_nodeEPS1_.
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
};

template <class _Tp>
struct deque;

typedef int _Tp;
typedef _Tp **_Map_pointer;

extern "C" void _ZNSt11_Deque_baseISsSaISsEE15_M_create_nodesEPPSsS3_(deque<_Tp> *, _Map_pointer, _Map_pointer);
extern "C" void _ZNSt15_Deque_iteratorISsRSsPSsE11_M_set_nodeEPS1_(_Deque_iterator<_Tp> *, _Map_pointer);

template <class _Tp>
struct deque {
    typedef _Deque_iterator<_Tp> iterator;
    _Tp **_M_map;
    size_t _M_map_size;
    iterator _M_start;
    iterator _M_finish;
    _Tp **_M_allocate_map(size_t __n) { return simple_alloc<_Tp *>::allocate(__n); }
};
extern "C" void deque_createNodes_SeEntityHolder(deque<_Tp> *, _Map_pointer, _Map_pointer);
extern "C" void deque_setIteratorNode_SeEntityHolder(_Deque_iterator<_Tp> *, _Map_pointer);


extern "C" void deque_initializeMap_SeEntityHolder(deque<_Tp> *d, size_t __num_elements) {
    size_t __num_nodes = __num_elements / 128 + 1;
    d->_M_map_size = max((size_t)8, __num_nodes + 2);
    d->_M_map = d->_M_allocate_map(d->_M_map_size);
    _Map_pointer __nstart = d->_M_map + (d->_M_map_size - __num_nodes) / 2;
    _Map_pointer __nfinish = __nstart + __num_nodes;
    deque_createNodes_SeEntityHolder(d, __nstart, __nfinish);
    deque_setIteratorNode_SeEntityHolder(&d->_M_start, __nstart);
    deque_setIteratorNode_SeEntityHolder(&d->_M_finish, __nfinish - 1);
    d->_M_start._M_cur = d->_M_start._M_first;
    d->_M_finish._M_cur = d->_M_finish._M_first + __num_elements % 128;
}
