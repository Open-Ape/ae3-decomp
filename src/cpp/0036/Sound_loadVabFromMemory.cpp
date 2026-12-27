#include "common.h"

typedef unsigned int size_t;

extern "C" {
size_t strlen(const char *s);
void *memcpy(void *d, const void *s, size_t n);
void *memmove(void *d, const void *s, size_t n);
s32 sprintf(char *buf, const char *fmt, ...);
extern const u32 D_0072BFB0;
extern const char D_0072BFB4;
extern char D_007140E0[];
extern char D_007140E8[];
extern char D_00714100[];
extern char D_00714118[];
extern char D_00714130[];
void std_throw_length_error(const char *msg);
s32 SHandle_h2p(s32) throw();
s32 SHandle_none(void) throw();
s32 CTask_getFolder(s32, const char *) throw();
s32 CTask_findChild(s32, const char *) throw();
s32 CTask_AddTask(s32, void *) throw();
void CTask_setName(s32, const char *) throw();
void CTask_setSubname(s32, const char *) throw();
void *operator_new(s32) throw();
void CVabdescTask_construct(void *) throw();
s32 CVabdescTask_getVabId(s32) throw();
s32 CVabdescTask_loadFromMemory(s32, s32, s32, s32, s32, u8) throw();
}

template <class T> struct less { bool operator()(const T &x, const T &y) const { return x < y; } };
struct Rep { u32 len, cap; s32 ref; bool is_shared() const { return ref > 0; } };
struct Str;
extern "C" Str &string_M_replace_safe_constCharRange(Str *self, char *i1, char *i2, const char *k1, const char *k2);
struct Str {
    char *p;
    Rep *rep() const { return &((Rep *)p)[-1]; }
    u32 size() const { return rep()->len; }
    char *data() const { return p; }
    Str &assign(const char *s) { return assign(s, strlen(s)); }
    Str &assign(const char *s, u32 n)
    {
        if (n > D_0072BFB0)
            std_throw_length_error(D_00714100);
        if (rep()->is_shared() || less<const char *>()(s, data()) || less<const char *>()(data() + size(), s))
            return string_M_replace_safe_constCharRange(this, data(), data() + size(), s, s + n);
        u32 pos = s - data();
        pos >= n ? memcpy(data(), s, n) : pos ? memmove(data(), s, n) : 0;
        rep()->len = n;
        data()[n] = D_0072BFB4;
        return *this;
    }
};
struct Str2;
extern "C" Str2 *string_assignCharsN(Str2 *a, const char *s, size_t n);
struct Str2 {
    char *p;
    Str2 &operator=(const char *s) { string_assignCharsN(this, s, strlen(s)); return *this; }
};

struct Node {
    s32 pad[7];
    Str s1C;
    Str2 s20;
    s32 pad2[2];
    u8 b2C;
};

struct New {
    s32 pad[12];
    static void *operator new(unsigned int n) { return operator_new(n); }
    New() throw() { CVabdescTask_construct(this); }
};

struct Root { s32 pad[3]; s32 fC; };
extern "C" Root *D_00697F10;

static inline Node *get(s32 h) { return (Node *)SHandle_h2p(h); }

/* Sets up a set of instruments from data that is already in memory, or returns the one of the same name; used when
 * music is loaded. */
extern "C" s32 Sound_loadVabFromMemory(s32 self, s32 a1, s32 a2, s32 a3, const char *name, s32 a5, u8 flag, u8 a7)
{
    s32 parent = CTask_getFolder(SHandle_h2p(D_00697F10->fC), D_007140E0);
    s32 found = CTask_findChild(SHandle_h2p(parent), name);
    char buf[128];
    s32 h;

    if (found == SHandle_none()) {
    h = CTask_AddTask(SHandle_h2p(parent), new New);
    CVabdescTask_loadFromMemory(SHandle_h2p(h), a1, a2, a3, a5, a7);
    get(h)->s1C.assign(D_007140E8);
    get(h)->s20 = D_00714118;
    get(h)->b2C = flag;
    CTask_setName(SHandle_h2p(h), name);
    sprintf(buf, D_00714130, CVabdescTask_getVabId(SHandle_h2p(h)));
    CTask_setSubname(SHandle_h2p(h), buf);
    return h;
    }
    return found;
}
