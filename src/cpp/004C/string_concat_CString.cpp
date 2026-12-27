// string_concat_CString: std::operator+(const char *lhs, const std::string &rhs) for the GCC 3.2 COW string:
// default-construct the result, reserve(len + rhs.size()), append the C string through the forward-iterator
// _M_replace, append rhs; the result is returned in the caller's slot (named return value).
#include "common.h"
typedef unsigned int size_t;

struct Alloc { Alloc() throw() {} Alloc(const Alloc &) throw() {} ~Alloc() throw(); };
struct Tag {};
struct Str;

extern "C" {
size_t strlen(const char *s) throw();
void allocator_destruct_Char(Alloc *a) throw();
void string_reserve(Str *s, size_t n) throw();
Str *string_M_replace_constCharRange(Str *s, char *i1, char *i2, const char *k1, const char *k2, Tag t) throw();
Str *string_append(Str *s, const Str &o) throw();
}
inline Alloc::~Alloc() throw() { allocator_destruct_Char(this); }

struct Rep {
    s32 len, cap, ref;
    char *refdata() { return (char *)(this + 1); }
    char *refcopy() { ref++; return refdata(); }
};
extern "C" Rep D_00772900;

struct Hider {
    char *p;
    Hider(char *d, const Alloc &) throw() : p(d) {}
};

struct Str {
    Hider h;
    Str() throw() : h(D_00772900.refcopy(), Alloc()) {}
    Str(const Str &o) throw();
    ~Str() throw();
    char *data() const { return h.p; }
    Rep *rep() const { return (Rep *)h.p - 1; }
    size_t size() const { return rep()->len; }
    char *iend() const { return data() + size(); }
    void reserve(size_t n) { string_reserve(this, n); }
    Str &append(const char *f, const char *l) { string_M_replace_constCharRange(this, iend(), iend(), f, l, Tag()); return *this; }
    Str &append(const Str &o) { string_append(this, o); return *this; }
};

extern "C" Str string_concat_CString(const char *lhs, const Str &rhs)
{
    size_t len = strlen(lhs);
    Str str;
    str.reserve(len + rhs.size());
    str.append(lhs, lhs + len);
    str.append(rhs);
    return str;
}
