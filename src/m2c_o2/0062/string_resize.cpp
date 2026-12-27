#include "common.h"

/* std::string::resize(size_type n, char c) (libstdc++, -O2) */

struct String;
struct Rep { u32 len; u32 cap; s32 ref; };

extern "C" {
extern u32 D_0072BFB0;   /* _Rep::_S_max_size */
extern char D_00729038[]; /* "basic_string::resize" */
void std_throw_length_error(const char *); /* __throw_length_error */
char *string_M_check(String *s, u32 pos);        /* _M_check */
char *string_M_fold(String *s, u32 pos, u32 n); /* _M_fold */
String &string_appendRepeatedChar(String *s, u32 n, char c); /* append(n, c) */
String &string_M_replace_charRange(String *s, char *i1, char *i2, char *k1, char *k2, s32 tag); /* _M_replace */
}

struct String {
    char *p;
    u32 size() const { return ((Rep *)p)[-1].len; }
    String &append_aux(u32 n, char c) { return string_appendRepeatedChar(this, n, c); }
    String &append(u32 n, char c) { return append_aux(n, c); }
    String &replace(char *i1, char *i2, char *k1, char *k2) { return string_M_replace_charRange(this, i1, i2, k1, k2, 0); }
    String &erase(u32 pos, u32 n = (u32)-1) { return replace(string_M_check(this, pos), string_M_fold(this, pos, n), p, p); }
};

/* Changes the string's length by removing trailing characters or filling new positions with the supplied character. */
extern "C" void string_resize(String *self, u32 n, char c) {
    if (n > D_0072BFB0) {
        std_throw_length_error(D_00729038);
    }
    u32 size = self->size();
    if (size < n) {
        self->append(n - size, c);
    } else if (n < size) {
        self->erase(n);
    }
}
