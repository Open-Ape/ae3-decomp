// luaParam_setNamespaceFromName: sets the global prefix string to name + "." or, for an empty name, to "".
#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef short v8hi __attribute__((vector_size(16)));

struct Alloc { Alloc() {} char pad; } __attribute__((aligned(16)));
struct Rep { s32 len, cap, ref; };
struct String;

extern "C" {
u32 strlen(const char *) throw();
void string_constructWithCString(String *, const char *, const Alloc *) throw();
String &string_assignCharsN(String *, const char *, u32) throw();
String &string_appendCharsN(String *, const char *, u32) throw();
String &string_assign(String *, const String &) throw();
void string_Rep_M_dispose(Rep *, Alloc *) throw();
void allocator_destruct_Char(Alloc *) throw();
void allocator_destruct_base_Char(String *) throw();
extern const char D_007193E0[];    // ""
extern const char D_00719400[];    // "."
}

struct String {
    char *p;
    String(const char *s, const Alloc &a = Alloc()) { string_constructWithCString(this, s, &a); }
    ~String()
    {
        Alloc a;
        string_Rep_M_dispose((Rep *)p - 1, &a);
        allocator_destruct_Char(&a);
        allocator_destruct_base_Char(this);
    }
    String &operator=(const char *s) { return string_assignCharsN(this, s, strlen(s)); }
    String &operator=(const String &s) { return string_assign(this, s); }
    String &operator+=(const char *s) { return string_appendCharsN(this, s, strlen(s)); }
} __attribute__((aligned(16)));

extern "C" String D_00745168;

static inline bool isZero(u128 v)
{
    v4si equal = __builtin_mips5900_pceqw((v4si)v, (v4si)(u128)0);
    v8hi mask = __builtin_mips5900_ppach((v8hi)(u128)0, (v8hi)equal);
    /* matching device: keep the mask in t7 so the zero test uses all four lanes, as in playSoundIfNamed. */
    register u64 difference asm("t7");
    /* matching device: invert the four packed comparison results together. */
    __asm__("nor %0,$0,%1" : "=r"(difference) : "r"(mask));
    register u64 wide asm("t7") = difference == 0;
    register s32 r asm("t7");
    return r;
}

struct Name {
    u128 a, b;
    bool empty() const { return isZero(a) && isZero(b); }
};

extern "C" void luaParam_setNamespaceFromName(Name name)
{
    if (name.empty()) {
        String &prefix = D_00745168;
        prefix = D_007193E0;
    } else {
        D_00745168 = String((const char *)&name);
        D_00745168 += D_00719400;
    }
}
