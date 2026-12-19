// Clears the string vector at D_00698020 (erase from begin to end).
// Adapted from the string destruction loop in func_005B4838.
// func_00627FC0 = _Rep::_M_destroy, func_00626C70 = ~allocator, func_0049C148 = ~_Alloc_hider.
#include "common.h"

struct Alloc { Alloc() throw() {} Alloc(const Alloc &) throw() {} ~Alloc() throw(); };
struct Rep;
extern "C" void func_00626C70(Alloc *a) throw();
extern "C" void func_0049C148(void *a) throw();
extern "C" void func_00627FC0(Rep *r, const Alloc &a) throw();
inline Alloc::~Alloc() throw() { func_00626C70(this); }

static inline s32 exchange_and_add(s32 *p, s32 v) { s32 r = *p; *p += v; return r; }

struct Rep {
    s32 len, cap, ref;
    void dispose(const Alloc &a) { if (exchange_and_add(&ref, -1) <= 0) func_00627FC0(this, a); }
};
struct Hider { char *p; ~Hider() { func_0049C148(this); } };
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

struct Vec { Str *start,*finish,*limit; };
extern Vec *D_00698020;
extern "C" void func_00364108()
{
    Vec *v = D_00698020;
    Str *start = v->start;
    Str *end = v->finish;
    Iter first(start);
    Iter last(v->finish);
    Iter current(first);
    /* matching device: keep the iterator copy in the stack frame. */
    asm("" : "+m"(first));
    for (; current != last; ++current) destroy(&*current);
    s32 n = end - start;
    v->finish -= n;
}
