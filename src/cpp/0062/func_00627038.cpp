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
char *func_00626CB0(const String *s, u32 pos);                 /* _M_check */
char *func_00626D00(const String *s, u32 pos, u32 n) throw();  /* _M_fold */
char *func_00628158(char *b, char *e, const allocator &a, s32 tag); /* _S_construct */
s32 func_00626F38(String *s, char *p, const allocator &a);    /* _Alloc_hider */
}

extern "C" void func_00627038(String *self, const String &str, u32 pos, u32 n) {
    allocator a;
    char *r = func_00626CB0(&str, pos);
    r = func_00628158(r, func_00626D00(&str, pos, n), allocator(), 0);
    func_00626F38(self, r, a);
}
