// std::string::_S_construct<const char *>(beg, end, alloc, forward_iterator_tag) (GCC 3.2 libstdc++ COW string).
// func_00415828 = __throw_logic_error, D_00772900 = _S_empty_rep_storage, func_00627F00 = _Rep::_S_create,
// func_00626D20 = _S_copy_chars (declared throw(): it only calls memcpy, so the try/catch(...) around it leaves no
// landing pad). The allocator() temporary in 'a == allocator()' gives the extra 16 bytes of stack frame.
// It is the last compiled function of .text. After it come _init (func_00628210, crti/crtn .init: jal frame_dummy
// func_001000A0, jal __do_global_ctors_aux func_00428AB8), which crt0 loads at 0x0010032C, and _fini (func_00628234).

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
void func_00415828(const char *msg);
Rep *func_00627F00(u32 n, const allocator &a);
void func_00626D20(char *p, const char *beg, const char *end) throw();
}

static inline bool is_null(const char *p) { return p == 0; }

extern "C" char *func_00628158(const char *beg, const char *end, const allocator &a, s32 tag)
{
    u32 dnew = end - beg;
    if (__builtin_expect(is_null(beg), 0))
        func_00415828(D_00729130);
    if (beg == end && a == allocator())
        return D_00772900.refcopy();
    Rep *r = func_00627F00(dnew, a);
    try {
        func_00626D20(r->refdata(), beg, end);
    } catch (...) {
        throw;
    }
    r->len = dnew;
    r->refdata()[dnew] = 0;
    return r->refdata();
}
