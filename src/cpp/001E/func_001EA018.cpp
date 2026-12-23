#include "common.h"
typedef int v4si __attribute__((vector_size(16)));

struct Name { v4si a, b; };
struct Alloc { char pad; } __attribute__((aligned(16)));
struct Rep { s32 len, cap, ref; };
struct String { char *p; } __attribute__((aligned(16)));

extern "C" {
extern char D_006DBC20[];
extern char D_006DBD48[];
extern char D_006DBD50[];
extern char D_006DBD20[];
extern char D_006DBD60[];
extern char D_006DBD70[];
Name Octaword_fromText(const char *s) throw();
void func_00627128(String *s, const char *str, Alloc *a) throw();
void func_00626D48(Rep *r, Alloc *a) throw();
void func_00626C70(Alloc *a) throw();
void func_00626C68(String *s) throw();
s32 func_00627C68(String *s, const char *str, s32 pos, s32 n) throw();
u32 strlen(const char *s) throw();
void func_001E96E8(void) throw();
void func_001E9B24(void) throw();
void func_001E9F40(Name n, void *a, void *b) throw();
void func_001E9DFC(void) throw();
void func_001E9E98(Name n) throw();
void func_001E9CE8(void) throw();
}

static inline bool Eq128(v4si a, v4si b)
{
    v4si t = __builtin_mips5900_pceqw(a, b);
    s32 r;
    __asm__("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(r) : "r"(t));
    return r;
}

static inline bool operator==(const Name &x, const Name &y)
{
    return Eq128(x.a, y.a) && Eq128(x.b, y.b);
}

static inline s32 find(String *s, const char *str)
{
    return func_00627C68(s, str, 0, strlen(str));
}

static inline void destroy(String *s, Alloc *a)
{
    func_00626D48((Rep *)s->p - 1, a);
    func_00626C70(a);
    func_00626C68(s);
}

extern "C" void func_001EA018(Name name, void *a1, void *a2)
{
    String s;
    Alloc a;
    func_00627128(&s, (const char *)&name, &a);
    if (name == Octaword_fromText(D_006DBC20)) {
        func_001E96E8();
    } else if (name == Octaword_fromText(D_006DBD48)) {
        func_001E9B24();
    } else if (name == Octaword_fromText(D_006DBD50)) {
        if (a1) {
            func_001E9F40(name, a1, a2);
        }
    } else if (name == Octaword_fromText(D_006DBD20)) {
        func_001E9DFC();
    } else if (~find(&s, D_006DBD60)) {
        func_001E9E98(Octaword_fromText(D_006DBD60));
    } else if (~find(&s, D_006DBD70)) {
        func_001E9CE8();
    }
    destroy(&s, &a);
}
