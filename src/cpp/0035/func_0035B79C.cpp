// Looks up an element by name in owner->list (a std::vector<Elem *>): builds std::string(name) (unused but
// constructed/destroyed), walks the vector and returns the first element whose name key equals
// Octaword_fromText(name), else 0. GCC 3.2 libstdc++ shape, placeholder names.
// func_00627128 = string(const char *, const allocator &), func_00626D48 = _Rep::_M_dispose,
// func_00626C70 = ~allocator, func_00626C68 = ~_Alloc_hider.
#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef short v8hi __attribute__((vector_size(16)));

// 128-bit compare, form (B) of docs/contributing/vu0_and_128bit.md (form A puts the && flag in v0).
static inline s32 Eq128(v4si a, v4si b)
{
    v4si t = __builtin_mips5900_pceqw(a, b);
    v8hi p = __builtin_mips5900_ppach((v8hi)(__int128_t)0, (v8hi)t);
    __int128_t w = (__int128_t)p;
    u64 lo = w;
    s32 r;
    __asm__("nor %0,$0,%1\n\tsltiu %0,%0,1" : "=r"(r) : "r"(lo));
    return r;
}

struct Name {
    v4si a, b;
    bool operator==(const Name &o) const { return Eq128(a, o.a) && Eq128(b, o.b); }
};

struct Alloc { Alloc() {} char pad; } __attribute__((aligned(16)));
struct Rep { s32 len, cap, ref; };
struct String;
struct Elem;

extern "C" {
void func_00627128(String *s, const char *str, const Alloc *a) throw();
void func_00626D48(Rep *r, Alloc *a) throw();
void func_00626C70(Alloc *a) throw();
void func_00626C68(String *s) throw();
Name *func_0035AC84(Elem *e) throw();
Name Octaword_fromText(const char *s) throw();
}

struct String {
    char *p;
    String(const char *s, const Alloc &a = Alloc()) { func_00627128(this, s, &a); }
    ~String()
    {
        Alloc a;
        func_00626D48((Rep *)p - 1, &a);
        func_00626C70(&a);
        func_00626C68(this);
    }
} __attribute__((aligned(16)));

template <typename _Iterator>
class __normal_iterator {
protected:
    _Iterator _M_current;
public:
    __normal_iterator() : _M_current(_Iterator()) {}
    explicit __normal_iterator(const _Iterator &__i) : _M_current(__i) {}
    Elem *&operator*() const { return *_M_current; }
    __normal_iterator &operator++() { ++_M_current; return *this; }
    const _Iterator &base() const { return _M_current; }
};

template <typename _Iterator>
inline bool operator!=(const __normal_iterator<_Iterator> &__lhs, const __normal_iterator<_Iterator> &__rhs)
{ return __lhs.base() != __rhs.base(); }

typedef __normal_iterator<Elem **> Iter;

struct Vec {
    s32 pad[3];
    Elem **_M_start;
    Elem **_M_finish;
    Iter begin() { return Iter(_M_start); }
    Iter end() { return Iter(_M_finish); }
};

struct Owner { Vec *v; };

extern "C" Elem *func_0035B79C(Owner *self, const char *name)
{
    String s(name);
    Iter it;
    for (it = self->v->begin(); it != self->v->end(); ++it) {
        if (*func_0035AC84(*it) == Octaword_fromText(name)) {
            return *it;
        }
    }
    return 0;
}
