// string_Rep_M_clone: std::string::_Rep::_M_clone(const allocator &, size_type __res) (GCC 3.2 libstdc++ COW string, -O2).
// string_Rep_S_create = _Rep::_S_create, string_Rep_M_destroy = _Rep::_M_destroy.
typedef unsigned int size_t;
struct Alloc { };
struct Rep;
extern "C" {
void *memcpy(void *, const void *, size_t) throw();
Rep *string_Rep_S_create(size_t cap, const Alloc &a);
void string_Rep_M_destroy(Rep *r, const Alloc &a);
}

struct Rep {
    size_t _M_length;
    size_t _M_capacity;
    int _M_references;
    char *_M_refdata() throw() { return (char *)(this + 1); }
    static Rep *_S_create(size_t cap, const Alloc &a) { return string_Rep_S_create(cap, a); }
    void _M_destroy(const Alloc &a) throw() { string_Rep_M_destroy(this, a); }
};

extern "C" char *string_Rep_M_clone(Rep *self, const Alloc &__alloc, size_t __res)
{
    const size_t __requested_cap = self->_M_length + __res;
    const size_t __pagesize = 4096;
    const size_t __malloc_header_size = 4 * sizeof(void *);
    const size_t __page_capacity = (__pagesize - __malloc_header_size - sizeof(Rep) - sizeof(char)) / sizeof(char);
    Rep *__r;
    if (__requested_cap > self->_M_capacity && __requested_cap > __page_capacity)
        __r = Rep::_S_create(__requested_cap > 2 * self->_M_capacity ? __requested_cap : 2 * self->_M_capacity, __alloc);
    else
        __r = Rep::_S_create(__requested_cap, __alloc);

    if (self->_M_length) {
        try {
            memcpy(__r->_M_refdata(), self->_M_refdata(), self->_M_length);
        } catch (...) {
            __r->_M_destroy(__alloc);
            throw;
        }
    }
    __r->_M_length = self->_M_length;
    return __r->_M_refdata();
}
