#include "common.h"
typedef unsigned int size_t;

extern "C" {
void *malloc(size_t) throw();
void *malloc_alloc_oom_malloc(size_t);
void std_throw_length_error(const char *msg);
extern char D_007290F8[];
extern size_t D_0072BFB0;
}

struct malloc_alloc {
    static void *allocate(size_t __n)
    {
        void *__result = malloc(__n);
        if (0 == __result) __result = malloc_alloc_oom_malloc(__n);
        return __result;
    }
};

template <class _Tp>
struct allocator {
    typedef malloc_alloc _Alloc;
    allocator() throw() {}
    allocator(const allocator &) throw() {}
    ~allocator() throw() {}
    _Tp *allocate(size_t __n, const void * = 0) { return __n != 0 ? (_Tp *)_Alloc::allocate(__n * sizeof(_Tp)) : 0; }
};

// libstdc++ basic_string<char>::_Rep::_S_create (malloc allocator). The page/sub-page
// sizes must fold to constants at every use, as enumerators do (const locals stay pseudos).
enum { __pagesize = 4096, __subpagesize = 128, __malloc_header_size = 4 * sizeof(void *) };

struct _Rep {
    size_t _M_length;
    size_t _M_capacity;
    s32 _M_references;
    void _M_set_sharable() { _M_references = 0; }
};

inline void *operator new(size_t, void *__p) throw() { return __p; }

/* Allocates a shareable string representation with room for the requested character capacity and a terminator,
 * initially recording zero length. */
extern "C" _Rep *string_Rep_S_create(size_t __capacity, const allocator<char> &__alloc)
{
    if (__capacity > D_0072BFB0)
        std_throw_length_error(D_007290F8);

    size_t __size = (__capacity + 1) * sizeof(char) + sizeof(_Rep);

    if ((__size + __malloc_header_size) > __pagesize) {
        size_t __extra = (__pagesize - ((__size + __malloc_header_size) % __pagesize)) % __pagesize;
        __capacity += __extra / sizeof(char);
        __size = (__capacity + 1) * sizeof(char) + sizeof(_Rep);
    } else if (__size > __subpagesize) {
        size_t __extra = (__subpagesize - ((__size + __malloc_header_size) % __subpagesize)) % __subpagesize;
        __capacity += __extra / sizeof(char);
        __size = (__capacity + 1) * sizeof(char) + sizeof(_Rep);
    }

    void *__place = allocator<char>(__alloc).allocate(__size);
    _Rep *__p = new (__place) _Rep;
    __p->_M_capacity = __capacity;
    __p->_M_set_sharable();
    __p->_M_length = 0;
    return __p;
}
