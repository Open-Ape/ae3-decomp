#include "common.h"

/* std::string::find(char c, size_type pos) const (libstdc++, -O2) */

struct Rep { u32 len; u32 cap; s32 ref; };

extern "C" void *memchr(const void *, int, u32);

struct String {
    char *p;
    const char *data() const { return p; }
    u32 size() const { return ((Rep *)p)[-1].len; }
};

static inline const char *traits_find(const char *s, u32 n, const char &a) {
    return (const char *)memchr(s, a, n);
}

/* Returns the first occurrence of a character at or after the starting position, or npos if it is absent. */
extern "C" u32 string_findChar(const String *self, char c, u32 pos) {
    u32 size = self->size();
    u32 ret = (u32)-1;
    if (pos < size) {
        const char *data = self->data();
        u32 n = size - pos;
        const char *p = traits_find(data + pos, n, c);
        if (p)
            ret = p - data;
    }
    return ret;
}
