#include "common.h"

/* std::string::_M_mutate(size_type pos, size_type len1, size_type len2) (GCC 3.2 libstdc++ COW string) */

struct allocator {
    allocator() {}
    allocator(const allocator &) {}
    ~allocator() {}
};

struct Rep;

extern "C" {
Rep *string_Rep_S_create(u32 capacity, const allocator &a);       /* _Rep::_S_create */
void string_Rep_M_destroy(Rep *rep, const allocator &a);           /* _Rep::_M_destroy */
void *memcpy(void *, const void *, u32) throw();
void *memmove(void *, const void *, u32) throw();
}
extern char D_0072BFB4; /* _Rep::_S_terminal */

static inline s32 exchange_and_add(s32 *mem, s32 val)
{
    s32 result = *mem;
    *mem += val;
    return result;
}

struct Rep {
    u32 _M_length;
    u32 _M_capacity;
    s32 _M_references;

    bool _M_is_shared() const { return _M_references > 0; }
    void _M_set_sharable() { _M_references = 0; }
    char *_M_refdata() throw() { return (char *)(this + 1); }
    void _M_dispose(const allocator &a)
    {
        if (exchange_and_add(&_M_references, -1) <= 0)
            string_Rep_M_destroy(this, a);
    }
    static Rep *_S_create(u32 cap, const allocator &a) { return string_Rep_S_create(cap, a); }
};

struct Hider : allocator { char *_M_p; };

struct String {
    Hider _M_dataplus;
    char *_M_data() const { return _M_dataplus._M_p; }
    char *_M_data(char *p) { return (_M_dataplus._M_p = p); }
    Rep *_M_rep() const { return &((Rep *)_M_data())[-1]; }
    u32 size() const { return _M_rep()->_M_length; }
    u32 capacity() const { return _M_rep()->_M_capacity; }
    allocator get_allocator() const { return _M_dataplus; }
};

/* Resizes a region for insertion, replacement or erasure, preserving surrounding characters and leaving any new space
 * for the caller to fill. */
extern "C" void string_M_mutate(String *self, u32 __pos, u32 __len1, u32 __len2)
{
    u32 __old_size = self->size();
    const u32 __new_size = __old_size + __len2 - __len1;
    const char *__src = self->_M_data() + __pos + __len1;
    const u32 __how_much = __old_size - __pos - __len1;

    if (self->_M_rep()->_M_is_shared() || __new_size > self->capacity()) {
        allocator __a = self->get_allocator();
        const u32 __page_capacity = (4096 - 4 * sizeof(void *) - sizeof(Rep) - sizeof(char)) / sizeof(char);
        Rep *__r;
        if (__new_size > self->capacity() && __new_size > __page_capacity)
            __r = Rep::_S_create(__new_size > 2 * self->capacity() ? __new_size : 2 * self->capacity(), __a);
        else
            __r = Rep::_S_create(__new_size, __a);
        char *__p = __r->_M_refdata();
        try {
            if (__pos)
                memcpy(__p, self->_M_data(), __pos);
            if (__how_much)
                memcpy(__p + __pos + __len2, __src, __how_much);
        } catch (...) {
            __r->_M_dispose(self->get_allocator());
            throw;
        }
        self->_M_rep()->_M_dispose(__a);
        self->_M_data(__p);
    } else if (__how_much && __len1 != __len2) {
        memmove(self->_M_data() + __pos + __len2, __src, __how_much);
    }
    self->_M_rep()->_M_set_sharable();
    self->_M_rep()->_M_length = __new_size;
    self->_M_data()[__new_size] = D_0072BFB4;
}
