// func_0037C27C: sets the global prefix string to name + "." or, for an empty name, to "".
#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef short v8hi __attribute__((vector_size(16)));

struct Alloc { Alloc() {} char pad; } __attribute__((aligned(16)));
struct Rep { s32 len, cap, ref; };
struct String;

extern "C" {
u32 strlen(const char *) throw();
void func_00627128(String *, const char *, const Alloc *) throw();
String &func_00627248(String *, const char *, u32) throw();
String &func_00627600(String *, const char *, u32) throw();
String &func_00627718(String *, const String &) throw();
void func_00626D48(Rep *, Alloc *) throw();
void func_00626C70(Alloc *) throw();
void func_00626C68(String *) throw();
extern const char D_007193E0[];    // ""
extern const char D_00719400[];    // "."
}

struct String {
    char *p;
    String(const char *s, const Alloc &a = Alloc()) { func_00627128(this, s, &a); }
    ~String()
    {
        Alloc a;
        func_00626D48((Rep *)p - 1, &a);
        func_00626C70(&a);
        func_00626C68(this);
    }
    String &operator=(const char *s) { return func_00627248(this, s, strlen(s)); }
    String &operator=(const String &s) { return func_00627718(this, s); }
    String &operator+=(const char *s) { return func_00627600(this, s, strlen(s)); }
} __attribute__((aligned(16)));

extern "C" String D_00745168;

static inline bool isZero(u128 v)
{
    v4si equal = __builtin_mips5900_pceqw((v4si)v, (v4si)(u128)0);
    v8hi mask = __builtin_mips5900_ppach((v8hi)(u128)0, (v8hi)equal);
    /* matching device: keep the mask in t7 so the zero test uses all four lanes, as in func_0037A7D0. */
    register s32 r asm("t7");
    /* matching device: invert the four packed comparison results together. */
    __asm__("nor %0,$0,%1" : "=r"(r) : "r"(mask));
    r = !r;
    return r;
}

struct Name {
    u128 a, b;
    bool empty() const { return isZero(a) && isZero(b); }
};

extern "C" void func_0037C27C(Name name)
{
    if (name.empty()) {
        String &prefix = D_00745168;
        prefix = D_007193E0;
    } else {
        D_00745168 = String((const char *)&name);
        D_00745168 += D_00719400;
    }
}
