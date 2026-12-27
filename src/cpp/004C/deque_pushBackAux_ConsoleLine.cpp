// deque_pushBackAux_ConsoleLine: std::deque<T *>::_M_push_back_aux(const value_type &) (GCC 3.2 libstdc++ shape, malloc_alloc,
// 512-byte node buffers: 128 four-byte elements per node).
typedef unsigned int size_t;
extern "C" {
void *malloc(size_t);
void *malloc_alloc_oom_malloc(size_t);
}

struct malloc_alloc {
    static void *allocate(size_t __n) {
        void *__result = malloc(__n);
        if (0 == __result) __result = malloc_alloc_oom_malloc(__n);
        return __result;
    }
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
extern "C" void deque_reallocateMap_ConsoleLine(deque<int> *d, size_t __nodes_to_add, bool __add_at_front);

template <class _Tp>
struct deque {
    typedef _Tp **_Map_pointer;
    typedef _Deque_iterator<_Tp> iterator;
    _Tp **_M_map;
    size_t _M_map_size;
    iterator _M_start;
    iterator _M_finish;
    _Tp *_M_allocate_node() { return (_Tp *)malloc_alloc::allocate(128 * sizeof(_Tp)); }
    void _M_reserve_map_at_back(size_t __nodes_to_add = 1) {
        if (__nodes_to_add + 1 > _M_map_size - (_M_finish._M_node - _M_map))
            deque_reallocateMap_ConsoleLine(this, __nodes_to_add, false);
    }
};

inline void *operator new(size_t, void *__p) throw() { return __p; }

extern "C" void deque_pushBackAux_ConsoleLine(deque<int> *d, const int &__t)
{
    int __t_copy = __t;
    d->_M_reserve_map_at_back();
    *(d->_M_finish._M_node + 1) = d->_M_allocate_node();
    new (d->_M_finish._M_cur) int(__t_copy);
    int **__new_node = d->_M_finish._M_node + 1;
    d->_M_finish._M_node = __new_node;
    d->_M_finish._M_first = *__new_node;
    d->_M_finish._M_last = d->_M_finish._M_first + 128;
    d->_M_finish._M_cur = d->_M_finish._M_first;
}
