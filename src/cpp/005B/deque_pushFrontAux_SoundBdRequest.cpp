// deque_pushFrontAux_SoundBdRequest: std::deque<T *>::_M_push_front_aux(const value_type &) (GCC 3.2 libstdc++ shape, malloc_alloc,
// 512-byte node buffers: 128 four-byte elements per node). The _Construct after _M_cur = _M_last - 1 is spelled
// out (null check on the new _M_cur, store through the saved _M_last as retail's -4(last)); the library
// _Construct(_M_cur, x) folds the store address to first + 508 instead.
typedef unsigned int size_t;
extern "C" {
void *malloc(size_t);
void free(void *);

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
    void _M_set_node(_Map_pointer __new_node) {
        _M_node = __new_node;
        _M_first = *__new_node;
        _M_last = _M_first + 128;
    }

};

template <class _Tp>
struct deque;
extern "C" void deque_reallocateMap_SoundBdRequest(deque<int> *d, size_t __nodes_to_add, bool __add_at_front);

template <class _Tp>
struct deque {
    typedef _Tp **_Map_pointer;
    typedef _Deque_iterator<_Tp> iterator;
    _Tp **_M_map;
    size_t _M_map_size;
    iterator _M_start;
    iterator _M_finish;
    _Tp *_M_allocate_node() { return (_Tp *)malloc_alloc::allocate(128 * sizeof(_Tp)); }
    void _M_reserve_map_at_front(size_t __nodes_to_add = 1) {
        if (__nodes_to_add > size_t(_M_start._M_node - _M_map))
            deque_reallocateMap_SoundBdRequest(this, __nodes_to_add, true);
    }
};

inline void *operator new(size_t, void *__p) throw() { return __p; }

template <class _T1, class _T2>
inline void _Construct(_T1 *__p, const _T2 &__value) { new ((void *)__p) _T1(__value); }

typedef _Deque_iterator<int> iterator;
extern "C" void deque_pushFrontAux_SoundBdRequest(deque<int> *d, const int &__t)
{
    int __t_copy = __t;
    d->_M_reserve_map_at_front();
    *(d->_M_start._M_node - 1) = d->_M_allocate_node();
    try {
        int **__new_node = d->_M_start._M_node - 1;
        d->_M_start._M_node = __new_node;
        d->_M_start._M_first = *__new_node;
        d->_M_start._M_last = d->_M_start._M_first + 128;
        int *__last = d->_M_start._M_last;
        d->_M_start._M_cur = __last - 1;
        if (d->_M_start._M_cur != 0)
            __last[-1] = __t_copy;
    } catch (...) {
        ++d->_M_start._M_cur;
        free(*(d->_M_start._M_node - 1));
        throw;
    }
}
