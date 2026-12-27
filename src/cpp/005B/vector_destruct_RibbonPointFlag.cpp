// std::_Vector_base<T*>::~_Vector_base() body: _M_deallocate(_M_start, _M_end_of_storage - _M_start)
typedef unsigned int size_t;
extern "C" {
void free(void *);
}

struct malloc_alloc {
    static void deallocate(void *__p, size_t)
    {
        free(__p);
        /* matching device: keep the last call from becoming a tail jump. */
        asm("");
    }
};
template <class _Tp>
struct simple_alloc {
    static void deallocate(_Tp *__p, size_t __n) { if (0 != __n) malloc_alloc::deallocate(__p, __n * sizeof(_Tp)); }
};

typedef void *_Tp;
struct _Vector_base {
    _Tp *_M_start;
    _Tp *_M_finish;
    _Tp *_M_end_of_storage;
    void _M_deallocate(_Tp *__p, size_t __n) { simple_alloc<_Tp>::deallocate(__p, __n); }
};



extern "C" void vector_destruct_RibbonPointFlag(_Vector_base *v) {
    v->_M_deallocate(v->_M_start, v->_M_end_of_storage - v->_M_start);
}
