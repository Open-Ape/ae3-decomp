#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

static inline s32 Eq128(v4si a, v4si b)
{
    v4si t = __builtin_mips5900_pceqw(a, b);
    s32 r;
    __asm__("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(r) : "r"(t));
    return r;
}

struct Name {
    v4si a, b;
    bool operator==(const Name &o) const { return Eq128(a, o.a) && Eq128(b, o.b); }
};

extern "C" {
extern char D_006DBD48[];
Name Octaword_fromText(const char *s) throw();
void func_001E9C74(void) throw();
void func_001E8380(const Name &) throw();
void func_001EEFE4(void) throw();
}
extern "C" void func_001E9F78(Name n)
{
    if (n == Octaword_fromText(D_006DBD48)) {
        func_001E9C74();
    } else {
        func_001E8380(n);
    }
    func_001EEFE4();
}
