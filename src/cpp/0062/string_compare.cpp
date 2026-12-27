#include "common.h"
typedef unsigned int size_t;

extern "C" s32 memcmp(const void *a, const void *b, size_t n) throw();

struct Rep { size_t _M_length; size_t _M_capacity; s32 _M_refcount; };

template <class T> inline const T &min(const T &a, const T &b) { if (b < a) return b; return a; }

struct String {
    char *_M_p;
    char *_M_data() const { return _M_p; }
    Rep *_M_rep() const { return &((Rep *)_M_data())[-1]; }
    size_t size() const { return _M_rep()->_M_length; }
    const char *data() const { return _M_data(); }
};

/* Returns zero for equal strings, a negative value if the first sorts earlier in byte order and a positive value
 * otherwise. */
extern "C" s32 string_compare(const String *self, const String &str)
{
    size_t size = self->size();
    size_t osize = str.size();
    s32 r = memcmp(self->_M_data(), str.data(), min(size, osize));
    if (!r)
        r = size - osize;
    return r;
}
