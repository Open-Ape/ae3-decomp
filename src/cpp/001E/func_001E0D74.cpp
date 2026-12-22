// func_001E0D74(obj, fmt, ...): when the debug-print flags allow it, formats into a 0x400-byte buffer
// (func_00432630 = vsnprintf) and hands it to func_001E0BC0 line by line through a COW std::string
// (push_back = replace(end, end, 1, c) func_00627A78, clear = _M_mutate func_00626D78; D_00772900 = empty rep;
// ~_Alloc_hider = func_00626C68 is declared out of line, config/cpp_symbols.txt).
#include "common.h"
typedef unsigned int size_t;

struct Alloc;
struct Rep { size_t len, cap; s32 ref; char *refdata() { return (char *)(this + 1); } char *refcopy() { ref++; return refdata(); } };
extern "C" const char D_0072BFB4;
static inline void assign(char &c1, const char &c2) { c1 = c2; }
struct String;

extern "C" {
extern Rep D_00772900;
extern u8 D_006354F3;
extern u8 D_006354E0;
extern u8 D_0063F8E8;
s32 func_00432630(char *buf, size_t n, const char *fmt, __builtin_va_list ap) throw();
void func_00626D48(Rep *r, const Alloc &a) throw();
void func_00626C70(Alloc *a) throw();
void func_00627A78(String *s, char *i1, char *i2, size_t n, char c) throw();
void func_00626D78(String *s, size_t pos, size_t n1, size_t n2) throw();
s32 func_001E0BC0(void *o, const char *s) throw();
}

struct Alloc { Alloc() {} Alloc(const Alloc &) {} ~Alloc() { func_00626C70(this); } };
struct Hider : Alloc {
    char *p;
    Hider(char *d, const Alloc &a) : Alloc(a), p(d) {}
    ~Hider() throw();
};

struct String {
    Hider h;
    String() : h(D_00772900.refcopy(), Alloc()) {}
    Alloc get_allocator() const { return h; }
    ~String() { func_00626D48(rep(), get_allocator()); }
    Rep *rep() const { return &((Rep *)h.p)[-1]; }
    size_t size() const { return rep()->len; }
    bool empty() const { return size() == 0; }
    char *end() { return h.p + size(); }
    void push_back(char c) { func_00627A78(this, end(), end(), 1, c); }
    const char *c_str() const { size_t n = size(); assign(h.p[n], D_0072BFB4); return h.p; }
    void clear() { func_00626D78(this, 0, size(), 0); }
};

static inline bool enabled() { return D_006354F3 && !D_006354E0; }

extern "C" void func_001E0D74(void *o, const char *fmt, ...)
{
    bool ok;
    if ((ok = enabled()) && D_0063F8E8) {
        char buf[0x400];
        __builtin_va_list ap;
        __builtin_stdarg_start(ap, fmt);
        func_00432630(buf, 0x400, fmt, ap);
        String s;
        for (char *p = buf; *p; p++) {
            s.push_back(*p);
            if (*p == '\n') {
                func_001E0BC0(o, s.c_str());
                s.clear();
            }
        }
        if (!s.empty())
            func_001E0BC0(o, s.c_str());
    }
}
