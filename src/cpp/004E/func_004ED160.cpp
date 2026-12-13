// Reconstructed container operation with placeholder class and field names.
typedef unsigned int size_t;
extern "C" {
void free(void *);
}
struct String { char *_M_p; char pad[12]; };
extern "C" void func_004ECF60(String *s) throw();
struct __false_type {};

inline void _Destroy(String *__p) { func_004ECF60(__p); }
inline void __destroy_aux(String *__first, String *__last, __false_type) {
    for (; __first != __last; ++__first)
        _Destroy(&*__first);
}
inline void _Destroy(String *__first, String *__last) { __destroy_aux(__first, __last, __false_type()); }

struct malloc_alloc {
    static void deallocate(void *__p, size_t) { free(__p); }
};
template <class _Tp>
struct simple_alloc {
    static void deallocate(_Tp *__p, size_t __n) { if (0 != __n) malloc_alloc::deallocate(__p, __n * sizeof(_Tp)); }
};

struct _Vector_base {
    String *_M_start;
    String *_M_finish;
    String *_M_end_of_storage;
    void _M_deallocate(String *__p, size_t __n) { simple_alloc<String>::deallocate(__p, __n); }
    ~_Vector_base() { _M_deallocate(_M_start, _M_end_of_storage - _M_start); }
};
struct vector : _Vector_base {
    ~vector() { _Destroy(_M_start, _M_finish); }
};
extern "C" void func_004ECF60(String *s) throw();


extern "C" void func_004ED160(vector *v) {
    v->~vector();
}
