// func_0026D24C: clears the result vector, then for every 16-byte table entry whose name (string table + entry.b)
// starts with `name` followed by NUL or a space, pushes {strs+a, strs+b, data+c, d}; returns the result count.
#include "common.h"

struct Entry { s32 a, b, c, d; };
struct Elem {
    const char *a, *b;
    void *c;
    s32 d;
    Elem(const char *a_, const char *b_, void *c_, s32 d_) : a(a_), b(b_), c(c_), d(d_) {}
};
struct Table {
    u8 *data; s32 pad4; char *strs; s32 count; Entry *entries;
    char *str(s32 off) { return strs + off; }
};
struct Out;

extern "C" {
void func_0026D1B0(Out *out) throw();
void func_0026D138(Out *out, const Elem &e) throw();
s32 func_0026D120(Out *out) throw();
u32 strlen(const char *s) throw();
s32 strncmp(const char *a, const char *b, u32 n) throw();
}

extern "C" s32 func_0026D24C(Table *t, const char *name, Out *out)
{
    Entry *e = t->entries;
    s32 i;

    func_0026D1B0(out);
    for (i = 0; i < t->count; i++, e++) {
        char *s = t->str(e->b);
        u32 len = strlen(name);
        if (strncmp(s, name, len) == 0) {
            char c = s[len];
            if (c == 0 || c == ' ')
                func_0026D138(out, Elem(t->str(e->a), s, t->data + e->c, e->d));
        }
    }
    return func_0026D120(out);
}
