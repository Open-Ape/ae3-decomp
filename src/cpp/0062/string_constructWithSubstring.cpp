#include "common.h"

/* std::string::basic_string(const string &str, size_type pos, size_type n)
 * The last 8 of its 152 bytes are the EH landing pad (jal _Unwind_Resume; nop). */

struct allocator {
    allocator() {}
    allocator(const allocator &) {}
    ~allocator() {}
};
struct String { char *p; };

extern "C" {
char *string_M_check(const String *s, u32 pos);                 /* _M_check */
char *string_M_fold(const String *s, u32 pos, u32 n) throw();  /* _M_fold */
char *string_S_construct_iterator(char *b, char *e, const allocator &a, s32 tag); /* _S_construct */
s32 string_Alloc_hider_construct(String *s, char *p, const allocator &a);    /* _Alloc_hider */
}

/* Copies up to the requested number of characters from another string and throws out_of_range if the start lies beyond
 * its end. */
extern "C" void string_constructWithSubstring(String *self, const String &str, u32 pos, u32 n) {
    allocator a;
    char *r = string_M_check(&str, pos);
    r = string_S_construct_iterator(r, string_M_fold(&str, pos, n), allocator(), 0);
    string_Alloc_hider_construct(self, r, a);
}
