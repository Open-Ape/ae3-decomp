#include "common.h"

/* std::string::replace(iterator i1, iterator i2, size_type n2, char c) (GCC 3.2 libstdc++ COW string):
 * string_M_mutate = _M_mutate, std_throw_length_error = __throw_length_error, D_0072BFB0 = _Rep::_S_max_size. */

struct String;
struct Rep { u32 len; u32 cap; s32 ref; };

extern "C" {
extern u32 D_0072BFB0;
extern char D_00729098[];
void std_throw_length_error(const char *s);
void string_M_mutate(String *s, u32 pos, u32 len1, u32 len2);
void *memset(void *p, int c, unsigned int n);
}

struct String {
    char *p;
    Rep *rep() const { return &((Rep *)p)[-1]; }
    u32 size() const { return rep()->len; }
    u32 max_size() const { return D_0072BFB0; }
};

/* Replaces the characters between two iterators with the requested number of copies of one character. */
extern "C" String &string_replaceRepeatedChar(String *self, char *i1, char *i2, u32 n2, char c)
{
    u32 n1 = i2 - i1;
    u32 off1 = i1 - self->p;
    if (self->max_size() - (self->size() - n1) <= n2)
        std_throw_length_error(D_00729098);
    string_M_mutate(self, off1, n1, n2);
    if (n2)
        memset(self->p + off1, c, n2);
    return *self;
}
