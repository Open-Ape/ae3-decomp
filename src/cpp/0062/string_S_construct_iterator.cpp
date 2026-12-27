// std::string::_S_construct<const char *>(beg, end, alloc, forward_iterator_tag) (GCC 3.2 libstdc++ COW string).
// std_throw_logic_error = __throw_logic_error, D_00772900 = _S_empty_rep_storage, string_Rep_S_create = _Rep::_S_create,
// string_S_copy_chars_iterator = _S_copy_chars (declared throw(): it only calls memcpy, so the try/catch(...) around it leaves no
// landing pad). The allocator() temporary in 'a == allocator()' gives the extra 16 bytes of stack frame.
// It is the last compiled function of .text. After it come _init (jal frame_dummy, jal __do_global_ctors_aux),
// which the start-up code calls, and _fini (src/asm/init_fini.S).

#include "common.h"
struct allocator {
    allocator() {}
    allocator(const allocator &) {}
    ~allocator() {}
};
inline bool operator==(const allocator &, const allocator &) { return true; }

struct Rep {
    u32 len, cap;
    s32 ref;
    char *refdata() { return (char *)(this + 1); }
    char *refcopy() { ref++; return refdata(); }
};

extern "C" {
extern char D_00729130[];
extern Rep D_00772900;
void std_throw_logic_error(const char *msg);
Rep *string_Rep_S_create(u32 n, const allocator &a);
void string_S_copy_chars_iterator(char *p, const char *beg, const char *end) throw();
}

static inline bool is_null(const char *p) { return p == 0; }

extern "C" char *string_S_construct_iterator(const char *beg, const char *end, const allocator &a, s32 tag)
{
    u32 dnew = end - beg;
    if (__builtin_expect(is_null(beg), 0))
        std_throw_logic_error(D_00729130);
    if (beg == end && a == allocator())
        return D_00772900.refcopy();
    Rep *r = string_Rep_S_create(dnew, a);
    try {
        string_S_copy_chars_iterator(r->refdata(), beg, end);
    } catch (...) {
        throw;
    }
    r->len = dnew;
    r->refdata()[dnew] = 0;
    return r->refdata();
}
