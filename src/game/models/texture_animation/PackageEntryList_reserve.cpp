/* std::vector<PackageEntry>: reserve, as the C++ library of the compiler (GCC 3.2) has it. The parts of the
 * library that it needs are repeated here with their own names. */
typedef unsigned int size_t;
struct E_00516E04 {
    int a, b, c, d;
    ~E_00516E04() {}
};
extern "C" {
void *malloc_alloc_allocate(size_t) throw();
E_00516E04 *PackageEntryList_copyPlain(E_00516E04 *first, E_00516E04 *last, E_00516E04 *result, int) throw();
void free(void *) throw();
}

template <class _Tp>
inline void _Destroy(_Tp *__pointer) { __pointer->~_Tp(); }
template <class _Tp>
inline void _Destroy(_Tp *__first, _Tp *__last)
{
    for (; __first != __last; ++__first)
        _Destroy(__first);
}

struct V_00516E04 {
    typedef E_00516E04 *pointer;
    pointer _M_start;
    pointer _M_finish;
    pointer _M_end_of_storage;
    pointer _M_allocate(size_t __n) { return __n != 0 ? (pointer)malloc_alloc_allocate(__n * sizeof(E_00516E04)) : 0; }
    void _M_deallocate(pointer __p, size_t __n) { if (__n != 0) free(__p); }
    size_t size() const { return size_t(_M_finish - _M_start); }
    size_t capacity() const { return size_t(_M_end_of_storage - _M_start); }
    pointer _M_allocate_and_copy(size_t __n, pointer __first, pointer __last)
    {
        pointer __result = _M_allocate(__n);
        PackageEntryList_copyPlain(__first, __last, __result, 0);
        return __result;
    }
    void reserve(size_t __n)
    {
        if (capacity() < __n) {
            const size_t __old_size = size();
            pointer __tmp = _M_allocate_and_copy(__n, _M_start, _M_finish);
            _Destroy(_M_start, _M_finish);
            _M_deallocate(_M_start, _M_end_of_storage - _M_start);
            _M_start = __tmp;
            _M_finish = __tmp + __old_size;
            _M_end_of_storage = _M_start + __n;
        }
    }
};

extern "C" void PackageEntryList_reserve(V_00516E04 *v, size_t n) { v->reserve(n); }
