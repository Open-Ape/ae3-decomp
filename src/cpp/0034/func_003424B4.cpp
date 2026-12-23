#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef long v2di __attribute__((mode(V2DI)));

/* matching device: packed equality reduction */
static inline int EQ128(u128 a, u128 b) {
    v4si eq = __builtin_mips5900_pceqw((v4si)a, (v4si)b);
    s32 r;
    asm("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(r) : "r"(eq));
    return r;
}

struct Name {
    u128 a, b;
    bool operator==(const Name &rhs) const {
        return EQ128(a, rhs.a) && EQ128(b, rhs.b);
    }
};

struct Owner {
    u8 pad[0x470];
    s32 flags;
};

/* matching device: compare each byte against the zero register */
static inline v4si zeroBytes(v4si value) {
    v4si result;
    asm("pceqb %0,%1,$0" : "=r"(result) : "r"(value));
    return result;
}

static inline s32 matches(u128 name, v4si input) {
    /* matching device: retain the pattern in t6 for comparison */
    register v4si pattern asm("$14") = input;
    v4si mask = zeroBytes(zeroBytes(pattern));
    v4si value = (v4si)__builtin_mips5900_pand((v2di)name, (v2di)mask);
    /* matching device: keep the filter result in t6 */
    register v4si eq asm("$14");
    /* matching device: word compare destination */
    asm("pceqw %0,%1,%2" : "=r"(eq) : "r"(value), "r"(pattern));
    /* matching device: reuse t6 for the scalar result */
    register s32 result asm("$14");
    /* matching device: reduce all four word comparisons */
    asm("ppach %0,$0,%1\n\tnot %0,%0\n\tsltiu %0,%0,1" : "=r"(result) : "r"(eq));
    return result;
}

extern "C" {
extern v4si D_00711300, D_00711310;
extern char D_00711320[];
void *func_00207F78();
s32 func_00236674();
s32 func_002366F0();
s32 func_00236780();
s32 func_002369B4();
s32 func_002368C0();
s32 func_00236878();
Name Octaword_fromText(const char *);

void func_003424B4(Owner *p) {
    s32 a = func_00236674();
    s32 b = func_002366F0();
    s32 c = func_00236780();
    Name current = *(Name *)func_00207F78();
    if (func_002369B4())
        p->flags |= 1;
    if ((!a && !b) || c)
        p->flags |= 2;
    if ((!a && !b) || c)
        p->flags |= 4;
    if (!b)
        p->flags |= 0x18;
    else
        p->flags |= 0x40;
    if (Octaword_fromText(D_00711320) == current)
        p->flags |= 0x20;
    if (matches(current.a, D_00711300) || matches(current.a, D_00711310))
        p->flags |= 0x80;
    if (func_002368C0())
        p->flags |= 0x100;
    if (func_00236878())
        p->flags |= 0x200;
}
}
