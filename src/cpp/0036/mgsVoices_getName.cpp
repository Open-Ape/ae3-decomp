// mgsVoices_getName: if the flag D_006981A4 is set, builds a COW std::string from the 32-byte name and looks for the
// first string of the vector D_00698178 that is a prefix of it (find() == 0); on a hit returns
// Octaword_fromText((s += D_00714AB0).c_str()), otherwise (or with the flag clear) the name unchanged.
// Name must be a char buffer (not vector words) for the copy of the result to stay ahead of the string's dispose.
#include "common.h"
typedef int v4si __attribute__((vector_size(16)));

struct Name { char buf[32]; } __attribute__((aligned(16)));
struct Alloc { char pad; Alloc() {} } __attribute__((aligned(16)));
struct Rep { s32 len, cap, ref; };
struct VStr { char *p; };
struct String;

extern "C" {
Name Octaword_fromText(const char *s) throw();
void string_constructWithCString(String *s, const char *str, const Alloc &a) throw();
void string_Rep_M_dispose(Rep *r, const Alloc &a) throw();
void allocator_destruct_Char(Alloc *a) throw();
void allocator_destruct_base_Char(String *s) throw();
s32 string_findCharsN(String *s, const char *str, s32 pos, s32 n) throw();
String *string_appendCharsN(String *s, const char *str, u32 n) throw();
u32 strlen(const char *s) throw();
extern u8 D_006981A4;
extern char D_00714AB0[];
extern char D_0072BFB4;
}

struct StrVec { VStr *start, *finish; };
extern "C" StrVec D_00698178;

struct String {
    char *p;
    String() {}
    // string(const char *, const allocator &): the allocator's address must be taken before the string's, so the
    // construction goes through a helper taking the allocator first (a constructor computes `this` first).
    static void make(const Alloc &a, const char *s, String *t) { string_constructWithCString(t, s, a); }
    ~String() { { Alloc a; string_Rep_M_dispose((Rep *)p - 1, a); allocator_destruct_Char(&a); } allocator_destruct_base_Char(this); }
    s32 find(const VStr &t) { return string_findCharsN(this, t.p, 0, ((Rep *)t.p - 1)->len); }
    String &operator+=(const char *str) { return *string_appendCharsN(this, str, strlen(str)); }
    const char *c_str() { p[((Rep *)p - 1)->len] = D_0072BFB4; return p; }
} __attribute__((aligned(16)));

template <class T> struct normal_iterator {
    T *cur;
    normal_iterator(T *q) : cur(q) {}
    T &operator*() const { return *cur; }
    normal_iterator &operator++() { ++cur; return *this; }
};
template <class T> static inline bool operator!=(const normal_iterator<T> &a, const normal_iterator<T> &b)
{
    return a.cur != b.cur;
}

extern "C" Name mgsVoices_getName(Name name)
{
    if (!D_006981A4) {
        return name;
    }
    String s;
    String::make(Alloc(), (const char *)&name, &s);
    for (normal_iterator<VStr> it(D_00698178.start); it != normal_iterator<VStr>(D_00698178.finish); ++it) {
        if (s.find(*it) == 0) {
            Name r = Octaword_fromText((s += D_00714AB0).c_str());
            return r;
        }
    }
    return name;
}
