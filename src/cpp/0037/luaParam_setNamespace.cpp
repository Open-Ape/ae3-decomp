// Sets the global std::string D_00745168 from a C string (GCC 3.2 libstdc++ COW basic_string): a null or empty
// argument assigns the default D_007193E0 (basic_string::assign(const char *) inlined, as in TagHandler_setTag:
// D_0072BFB0 = _S_max_size, std_throw_length_error = __throw_length_error, string_M_replace_safe_constCharRange = _M_replace_safe,
// D_0072BFB4 = _S_terminal); otherwise the string is set to string(s) (string_assign = operator=) and the
// suffix D_00719400 is appended (string_appendCharsN = append(const char *, size_type)).
#include "common.h"

extern "C" {
u32 strlen(const char *s);
void *memcpy(void *d, const void *s, u32 n);
void *memmove(void *d, const void *s, u32 n);
extern const u32 D_0072BFB0;
extern const char D_0072BFB4;
extern const char D_007193E0[];
extern const char D_007193E8[];
extern const char D_00719400[];
void std_throw_length_error(const char *msg);
}

struct Alloc { Alloc() throw() {} char pad; } __attribute__((aligned(16)));
template <class T> struct less { bool operator()(const T &x, const T &y) const { return x < y; } };
struct Rep { u32 len, cap; s32 ref; bool is_shared() const { return ref > 0; } };
struct Str;
struct String { char *p; } __attribute__((aligned(16)));
extern "C" {
Str &string_M_replace_safe_constCharRange(Str *self, char *i1, char *i2, const char *k1, const char *k2);
void string_constructWithCString(String *s, const char *str, const Alloc *a) throw();
Str *string_assign(Str *a, const String *b) throw();
Str *string_appendCharsN(Str *self, const char *s, u32 n) throw();
void string_Rep_M_dispose(Rep *r, const Alloc *a) throw();
void allocator_destruct_Char(Alloc *a) throw();
void allocator_destruct_base_Char(String *s) throw();
}
struct Str {
    char *p;
    Rep *rep() const { return &((Rep *)p)[-1]; }
    u32 size() const { return rep()->len; }
    char *data() const { return p; }
    Str &assign(const char *s) { return assign(s, strlen(s)); }
    Str &assign(const char *s, u32 n)
    {
        if (n > D_0072BFB0)
            std_throw_length_error(D_007193E8);
        if (rep()->is_shared() || less<const char *>()(s, data()) || less<const char *>()(data() + size(), s))
            return string_M_replace_safe_constCharRange(this, data(), data() + size(), s, s + n);
        u32 pos = s - data();
        pos >= n ? memcpy(data(), s, n) : pos ? memmove(data(), s, n) : 0;
        rep()->len = n;
        data()[n] = D_0072BFB4;
        return *this;
    }
    Str &operator=(const char *s) { return assign(s); }
    Str &append(const char *s) { return *string_appendCharsN(this, s, strlen(s)); }
};

extern "C" Str D_00745168;

static inline void destroy(String *s)
{
    Alloc a;
    string_Rep_M_dispose((Rep *)s->p - 1, &a);
    allocator_destruct_Char(&a);
    allocator_destruct_base_Char(s);
}

extern "C" void luaParam_setNamespace(const char *s)
{
    if (s == 0 || strlen(s) == 0) {
        Str *g = &D_00745168;
        *g = D_007193E0;
    } else {
        {
            String t;
            Alloc a;
            string_constructWithCString(&t, s, &a);
            string_assign(&D_00745168, &t);
            destroy(&t);
        }
        D_00745168.append(D_00719400);
    }
}
