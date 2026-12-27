#include "common.h"

/* std::string::append(const char *s, size_type n) (libstdc++, -O2) */

struct String;
struct Rep { u32 len; u32 cap; s32 ref; };

extern "C" {
void string_reserve(String *s, u32 n);    /* reserve */
char *string_M_iend(String *s);          /* _M_iend */
String &string_M_replace_safe_constCharRange(String *s, char *i1, char *i2, const char *k1, const char *k2); /* _M_replace_safe */
}

struct String {
    char *p;
    Rep *rep() const { return &((Rep *)p)[-1]; }
    u32 size() const { return rep()->len; }
    u32 capacity() const { return rep()->cap; }
};

/* Adds the specified number of characters from a buffer to the end of the string, including any embedded nulls. */
extern "C" String &string_appendCharsN(String *self, const char *s, u32 n) {
    u32 len = n + self->size();
    if (len > self->capacity()) {
        string_reserve(self, len);
    }
    return string_M_replace_safe_constCharRange(self, string_M_iend(self), string_M_iend(self), s, s + n);
}
