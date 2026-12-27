// vector_destroyRange_String: std::_Destroy(first, last) for a range of COW std::string (GCC 3.2 libstdc++ shape).
// string_Rep_M_destroy = _Rep::_M_destroy, allocator_destruct_Char = ~allocator, string_Alloc_hider_destruct = ~_Alloc_hider.
#include "common.h"

struct Alloc { Alloc() throw() {} Alloc(const Alloc &) throw() {} ~Alloc() throw(); };
struct Rep;
extern "C" void allocator_destruct_Char(Alloc *a) throw();
extern "C" void string_Alloc_hider_destruct(void *a) throw();
extern "C" void string_Rep_M_destroy(Rep *r, const Alloc &a) throw();
inline Alloc::~Alloc() throw() { allocator_destruct_Char(this); }

static inline s32 exchange_and_add(s32 *p, s32 v) { s32 r = *p; *p += v; return r; }

struct Rep {
    s32 len, cap, ref;
    void dispose(const Alloc &a) { if (exchange_and_add(&ref, -1) <= 0) string_Rep_M_destroy(this, a); }
};
struct Hider { char *p; ~Hider() { string_Alloc_hider_destruct(this); } };
struct Str {
    Hider h;
    Rep *rep() const { return &((Rep *)h.p)[-1]; }
    Alloc get_allocator() const { return *(const Alloc *)&h; }
    ~Str() { rep()->dispose(get_allocator()); }
};

template <class T> inline void destroy(T *p) { p->~T(); }

struct Iter {
    Str *cur;
    Iter() {}
    explicit Iter(Str *const &p) : cur(p) {}
    Str &operator*() const { return *cur; }
    Iter &operator++() { ++cur; return *this; }
    Str *const &base() const { return cur; }
};
inline bool operator!=(const Iter &a, const Iter &b) { return a.base() != b.base(); }

extern "C" void vector_destroyRange_String(Iter first, Iter last)
{
    for (; first != last; ++first) destroy(&*first);
}
