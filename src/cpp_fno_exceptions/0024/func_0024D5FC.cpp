/* The delimiter search and two substring assignments suggest a path split
 * into name and extension using GCC 3.2 copy-on-write strings. */
/* matching device: -fno-exceptions omits constructor cleanup on the string assignment path. */
#include "common.h"

typedef unsigned int size_t;

struct Alloc { Alloc() throw() {} Alloc(const Alloc &) throw() {} ~Alloc() throw(); };
extern "C" void func_00626C70(Alloc *a) throw();
inline Alloc::~Alloc() throw() { func_00626C70(this); }

struct Rep {
    size_t len, cap;
    s32 ref;
    char *refdata() { return (char *)(this + 1); }
    char *refcopy() { ++ref; return refdata(); }
    void dispose(const Alloc &a);
};
extern "C" Rep D_00772900;
extern "C" void func_00626D48(Rep *r, const Alloc *a) throw();
inline void Rep::dispose(const Alloc &a) { func_00626D48(this, &a); }

extern "C" {
void *memcpy(void *, const void *, size_t);
void *memmove(void *, const void *, size_t);
extern const u32 D_0072BFB0;
extern const char D_0072BFB4;
extern const char D_006EB180[];
void func_00415988(const char *) throw();
}
template <class T> struct less { bool operator()(const T &x, const T &y) const { return x < y; } };
struct Str;
extern "C" Str &func_0049C0A4(Str *self, char *i1, char *i2, const char *k1, const char *k2);
extern "C" void func_00626C68(Str *s) throw();
extern "C" void func_00626FB0(Str *a, const Str *b) throw();
extern "C" Str *func_00627718(Str *a, const Str *b) throw();
extern "C" size_t func_00627CF8(const Str *s, char c, size_t pos) throw();
extern "C" void func_00627038(Str *self, const Str *str, size_t pos, size_t n) throw();
extern "C" s32 func_004159F8(const char *) throw();
extern "C" size_t strlen(const char *) throw();
extern "C" const char D_006EB178[];
extern "C" const char D_006EB198[];

struct Str {
    char *p;
    Str() : p(D_00772900.refcopy()) { Alloc(); }
    Str(const Str &s) { func_00626FB0(this, &s); }
    Str(const Str &s, size_t pos, size_t n) { func_00627038(this, &s, pos, n); }
    ~Str() { rep()->dispose(get_allocator()); func_00626C68(this); }
    Rep *rep() const { return &((Rep *)p)[-1]; }
    size_t size() const { return rep()->len; }
    Alloc get_allocator() const { return *(const Alloc *)this; }
    Str &operator=(const Str &o) { return *func_00627718(this, &o); }
    char *data() const { return p; }
    /* matching device: inline string assignment in the constructor. */
    __attribute__((always_inline)) Str &assign(const char *s, u32 n)
    {
        if (n > D_0072BFB0)
            func_00415988(D_006EB180);
        if (rep()->ref > 0 || less<const char *>()(s, data()) || less<const char *>()(data() + size(), s))
            return func_0049C0A4(this, data(), data() + size(), s, s + n);
        u32 pos = s - data();
        if (pos >= n)
            memcpy(data(), s, n);
        else if (pos)
            memmove(data(), s, n);
        rep()->len = n;
        data()[n] = D_0072BFB4;
        return *this;
    }
    Str &operator=(const char *s) { return assign(s, strlen(s)); }
    size_t find(char c, size_t pos = 0) const { return func_00627CF8(this, c, pos); }
    Str substr(size_t pos = 0, size_t n = (size_t)-1) const
    {
        if (pos > size()) func_004159F8(D_006EB198);
        return Str(*this, pos, n);
    }
};

inline void *operator new(size_t, void *p) { return p; }

struct Obj {
    Str name;
    Str ext;
    s32 a;
    s32 b;
    Obj(Str &path, s32 a_, s32 b_) : a(a_), b(b_)
    {
        size_t pos = path.find('.');
        if (pos == (size_t)-1) {
            name = path;
            ext = D_006EB178;
        } else {
            name = path.substr(0, pos);
            ext = path.substr(pos + 1);
        }
    }
};

extern "C" void func_0024D5FC(Obj *self, Str &path, s32 a, s32 b)
{
    new (self) Obj(path, a, b);
}
