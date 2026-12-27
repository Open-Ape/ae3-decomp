// ScrollConsole_print(obj, fmt, ...): when the debug-print flags allow it, formats into a 0x400-byte buffer
// (vsnprintf = vsnprintf) and hands it to ScrollConsole_addLine line by line through a COW std::string
// (push_back = replace(end, end, 1, c) string_replaceRepeatedChar, clear = _M_mutate string_M_mutate; D_00772900 = empty rep;
// ~_Alloc_hider = allocator_destruct_base_Char is declared out of line, config/cpp_symbols.txt).
#include "common.h"
typedef unsigned int size_t;

struct Alloc;
struct Rep { size_t len, cap; s32 ref; char *refdata() { return (char *)(this + 1); } char *refcopy() { ref++; return refdata(); } };
extern "C" const char D_0072BFB4;
static inline void assign(char &c1, const char &c2) { c1 = c2; }
struct String;

extern "C" {
extern Rep D_00772900;
extern u8 preference_scroll_console;
extern u8 preference_hideAll;
extern u8 D_0063F8E8;
s32 vsnprintf(char *buf, size_t n, const char *fmt, __builtin_va_list ap) throw();
void string_Rep_M_dispose(Rep *r, const Alloc &a) throw();
void allocator_destruct_Char(Alloc *a) throw();
void string_replaceRepeatedChar(String *s, char *i1, char *i2, size_t n, char c) throw();
void string_M_mutate(String *s, size_t pos, size_t n1, size_t n2) throw();
s32 ScrollConsole_addLine(void *o, const char *s) throw();
}

struct Alloc { Alloc() {} Alloc(const Alloc &) {} ~Alloc() { allocator_destruct_Char(this); } };
struct Hider : Alloc {
    char *p;
    Hider(char *d, const Alloc &a) : Alloc(a), p(d) {}
    ~Hider() throw();
};

struct String {
    Hider h;
    String() : h(D_00772900.refcopy(), Alloc()) {}
    Alloc get_allocator() const { return h; }
    ~String() { string_Rep_M_dispose(rep(), get_allocator()); }
    Rep *rep() const { return &((Rep *)h.p)[-1]; }
    size_t size() const { return rep()->len; }
    bool empty() const { return size() == 0; }
    char *end() { return h.p + size(); }
    void push_back(char c) { string_replaceRepeatedChar(this, end(), end(), 1, c); }
    const char *c_str() const { size_t n = size(); assign(h.p[n], D_0072BFB4); return h.p; }
    void clear() { string_M_mutate(this, 0, size(), 0); }
};

static inline bool enabled() { return preference_scroll_console && !preference_hideAll; }

extern "C" void ScrollConsole_print(void *o, const char *fmt, ...)
{
    bool ok;
    if ((ok = enabled()) && D_0063F8E8) {
        char buf[0x400];
        __builtin_va_list ap;
        __builtin_stdarg_start(ap, fmt);
        vsnprintf(buf, 0x400, fmt, ap);
        String s;
        for (char *p = buf; *p; p++) {
            s.push_back(*p);
            if (*p == '\n') {
                ScrollConsole_addLine(o, s.c_str());
                s.clear();
            }
        }
        if (!s.empty())
            ScrollConsole_addLine(o, s.c_str());
    }
}
