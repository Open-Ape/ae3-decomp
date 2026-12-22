// func_00252924: region-code fix-up of a std::string (GCC 3.2 COW basic_string). For D_006354CC 5..8 it does
// replace(6, 2, "uk") with the libstdc++ replace(pos, n1, s, n2) body inlined (throws via func_004159F8 /
// func_00415988, _M_replace_safe = func_0049C0A4, _M_replace = func_004CDAAC with _M_check/_M_fold); for 10..13
// it calls the library replace(6, 3, "uk2", n) = func_00627930 (the -Os inline budget is used up by then).
// The shared/aliasing test is a bool-returning inline helper (retail tests the flag with andi 0xff), and k2 is
// formed as n2 + s (retail addu operand order).
#include "common.h"

extern "C" {
u32 strlen(const char *s);
extern const u32 D_0072BFB0;
extern s32 D_006354CC;
extern const char D_006EB330[];
extern const char D_006EB338[];
extern const char D_006EB340[];
void func_004159F8(const char *msg);
void func_00415988(const char *msg);
s32 func_002527A4(void *);
}

template <class T> struct less { bool operator()(const T &x, const T &y) const { return x < y; } };
struct forward_iterator_tag {};
struct Rep { u32 len, cap; s32 ref; bool is_shared() const { return ref > 0; } };
struct Str;
extern "C" {
Str &func_0049C0A4(Str *self, char *i1, char *i2, const char *k1, const char *k2);
Str &func_00627930(Str *self, u32 pos, u32 n1, const char *s, u32 n2);
char *func_00626CB0(Str *self, u32 pos);
char *func_00626D00(Str *self, u32 pos, u32 n);
Str &func_004CDAAC(Str *self, char *i1, char *i2, const char *k1, const char *k2, forward_iterator_tag t);
}
struct Str {
    char *p;
    Rep *rep() const { return &((Rep *)p)[-1]; }
    u32 size() const { return rep()->len; }
    char *data() const { return p; }
    bool unsafe(const char *s, u32 sz) const
    {
        return rep()->is_shared() || less<const char *>()(s, data()) || less<const char *>()(data() + sz, s);
    }
    Str &replace(u32 pos, u32 n1, const char *s, u32 n2)
    {
        const u32 sz = size();
        if (pos > sz)
            func_004159F8(D_006EB340);
        if (sz - n1 > D_0072BFB0 - n2)
            func_00415988(D_006EB340);
        const bool testn1 = n1 < sz - pos;
        const u32 foldn1 = testn1 ? n1 : sz - pos;
        if (unsafe(s, sz))
            return func_0049C0A4(this, data() + pos, data() + pos + foldn1, s, (const char *)(n2 + (u32)s));
        return func_004CDAAC(this, func_00626CB0(this, pos), func_00626D00(this, pos, n1), s, (const char *)(n2 + (u32)s), forward_iterator_tag());
    }
    Str &replace(u32 pos, u32 n1, const char *s) { return replace(pos, n1, s, strlen(s)); }
};

extern "C" void func_00252924(Str *s)
{
    switch (D_006354CC) {
    case 5:
    case 6:
    case 7:
    case 8:
        if (!func_002527A4(s))
            s->replace(6, 2, D_006EB338);
        break;
    case 10:
    case 11:
    case 12:
    case 13:
        if (!func_002527A4(s))
            func_00627930(s, 6, 3, D_006EB330, strlen(D_006EB330));
        break;
    }
}
