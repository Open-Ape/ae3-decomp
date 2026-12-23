#include "common.h"

typedef int Words __attribute__((vector_size(16)));
typedef short Halves __attribute__((vector_size(16)));

/* Each name is compared as two groups of four words. */
static inline s32 equalHalf(u128 a, u128 b)
{
    Words mask = __builtin_mips5900_pceqw((Words)a, (Words)b);
    Halves packed = __builtin_mips5900_ppach((Halves)(s128)0, (Halves)mask);
    s128 full = (s128)packed;
    u64 bits = full;
    s32 result;
    /* matching device: test the inverted 64-bit mask. */
    asm("sltiu %0,%1,1" : "=r"(result) : "r"(~bits));
    return result;
}

/* Compares four words like equalHalf; the zero test of the inverted mask stays a real comparison. */
static inline s64 equalFirst(u128 a, u128 b)
{
    Words mask = __builtin_mips5900_pceqw((Words)a, (Words)b);
    Halves packed = __builtin_mips5900_ppach((Halves)(s128)0, (Halves)mask);
    s128 full = (s128)packed;
    u64 bits = full;
    u64 inverted;
    /* matching device: keep the inversion separate so the comparison can pair with a stack store. */
    asm("nor %0,$0,%1" : "=r"(inverted) : "r"(bits));
    s64 result = 0;
    if (inverted == 0) {
        result = 1;
        bits = 0; /* matching device: defer the zero-test conversion until after combine. */
    }
    return result;
}

struct Name {
    u128 lo, hi;

    bool operator==(const Name &other) const
    {
        return equalFirst(lo, other.lo) && equalHalf(hi, other.hi);
    }
};

/* Inferred GCC copy-on-write string layout. The representation precedes the text. */
struct Rep { u32 len, cap; s32 refs; };
struct Alloc { Alloc() {} char pad; } __attribute__((aligned(16)));
struct Str;

extern "C" {
extern const Name D_006EF890, D_006EF8B0;
extern const char D_006EF8D0[], D_006EF8D8[];
extern char D_0072BFB4;

u32 strlen(const char *) throw();
void *TutoControllerEntity_create() throw();
/* matching device: pass the returned name by address; the definition takes the same 32 bytes by value. */
void func_002911F0(const Name &) throw();
void func_00291218() throw();
void func_0029128C(const Name &) throw();
Name Octaword_fromText(const char *) throw();
void func_00627128(Str *, const char *, const Alloc *) throw();
void func_00626FB0(Str *, const Str *) throw();
Str &func_00627600(Str *, const char *, u32) throw();
u32 func_00627C68(const Str *, const char *, u32, u32) throw();
void func_00626D48(Rep *, Alloc *) throw();
void func_00626C70(Alloc *) throw();
void func_00626C68(Str *) throw();
}

struct Str {
    char *p;
    Str(const char *s, const Alloc &a = Alloc()) { func_00627128(this, s, &a); }
    Str(const Str &o) { func_00626FB0(this, &o); }
    ~Str()
    {
        Alloc a;
        func_00626D48((Rep *)p - 1, &a);
        func_00626C70(&a);
        func_00626C68(this);
    }
    u32 find(const char *s, u32 pos = 0) const { return func_00627C68(this, s, pos, strlen(s)); }
    Str &append(const char *s) { return func_00627600(this, s, strlen(s)); }
    const char *c_str() const
    {
        p[((Rep *)p - 1)->len] = D_0072BFB4;
        return p;
    }
} __attribute__((aligned(16)));

static inline Str operator+(const Str &a, const char *b)
{
    Str r(a);
    r.append(b);
    return r;
}

/* Opens, closes or replaces the scene the name selects. */
extern "C" void func_00525054(void *, Name name)
{
    Name open, close;
    if (name == (open = D_006EF890)) {
        TutoControllerEntity_create();
    } else if (name == (close = D_006EF8B0)) {
        func_00291218();
    } else {
        Str text((const char *)&name);
        if (text.find(D_006EF8D0) == 0) {
            func_0029128C(name);
        } else {
            Str path = Str(D_006EF8D8) + (const char *)&name;
            func_002911F0(Octaword_fromText(path.c_str()));
        }
    }
}
