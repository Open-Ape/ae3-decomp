#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef short v8hi __attribute__((vector_size(16)));

/* matching device: reduce the four packed equality results to a scalar flag. */
static inline bool equalHalf(u128 a, u128 b)
{
    v4si t = __builtin_mips5900_pceqw((v4si)a, (v4si)b);
    v8hi p = __builtin_mips5900_ppach((v8hi)(__int128_t)0, (v8hi)t);
    __int128_t w = (__int128_t)p;
    u64 lo = w;
    s32 r;
    u64 n = ~lo;
    __asm__("sltiu %0,%1,1" : "=r"(r) : "r"(n));
    return r;
}

/* matching device: keep the first half comparison separate from the flag clear. */
static inline bool firstHalf(u128 a, u128 b)
{
    v4si t = __builtin_mips5900_pceqw((v4si)a, (v4si)b);
    v8hi p = __builtin_mips5900_ppach((v8hi)(__int128_t)0, (v8hi)t);
    __int128_t w = (__int128_t)p;
    u64 lo = w;
    s32 r;
    __asm__("nor %0,$0,%1\n\tsltiu %0,%0,1" : "=r"(r) : "r"(lo));
    /* matching device: release the comparison register before clearing the result. */
    __asm__ volatile ("" : "+r"(r));
    return r;
}

struct Name {
    u128 a, b;
    Name() {}
    Name(const Name &o) { __builtin_memcpy(this, &o, sizeof(Name)); }
    const char *suffix() const { return (const char *)this + 8; }
    bool matches(Name o) const
    {
        /* matching device: keep the byte test at the short-circuit join. */
        s32 same;
        bool first = firstHalf(a, o.a);
        same = 0;
        if (first) same = equalHalf(b, o.b);
        __asm__("" : "+r"(same));
        return (u8)same;
    }
    bool operator==(Name o) const { return equalHalf(a, o.a) && equalHalf(b, o.b); }
    bool empty() const { return equalHalf(a, 0) && equalHalf(b, 0); }
};

/* The object keeps its default behaviour name at 0x40. */
struct Source { u8 pad[0x40]; Name name; };

extern "C" {
extern Name D_007058B0, D_007058D0, D_007058F0, D_00705910, D_00705930, D_00705950;
extern Name D_00705970, D_00705990, D_007059B0, D_007059D0, D_007059F0, D_00705A10;
extern Name D_00705A30, D_00705A50, D_00705A70, D_00705A90, D_00705AB0, D_00705AD0;
extern Name D_00705AF0, D_00705B10, D_00705B30, D_00705B50, D_00705B70, D_00705B90;
extern Name D_00705BB0, D_00705BD0, D_00705BF0, D_00705C10, D_00705C30, D_00705C50;
extern Name D_00705C70, D_00705C90;
Name Octaword_fromText(const char *);
s32 func_0044BDD8(u128, u128);
void *func_0030CACC(void *, s32, s32, s32, s32);
void *func_00312A34(void *, s32);
void *func_0030CD90(void *, s32, s32, s32, u8);
void *func_0030CB88(void *, s32, s32, s32);
void *func_0030CED8(void *);
void *func_0030CD1C(void *, s32, s32, s32);
void *func_0030CC24(void *, const Name &, s32, s32, s32);
void *func_0030CE10(void *, s32);
void *func_0030D078(void *, s32, s32);
void *func_003126A4(void *, s32, s32, s32);
void *func_003129D0(void *, s32, s32);
void *func_003157D0(void *, s32);
void *func_003158E4(void *, s32);
void *func_00315940(void *, s32);
void *func_0031587C(void *, s32, s32);
void *func_0031582C(void *);
void *func_0030CFA0(void *, s32);
void *func_00312908(void *, s32, s32);
void *func_003160E0(void *, s32, u8, s32, s32, s32);
void *func_0030CF1C(void *, u8, s32, s32, s32);
void *func_0030CE64(void *, s32, s32, s32);
void *func_00316CEC(void *, s32, s32);
void *func_0031296C(void *, s32, s32);
void *func_0030CCA8(void *, s32, s32, s32);
void *func_0030CB50(void *);
}

typedef char v16qi __attribute__((vector_size(16)));
typedef long v2di __attribute__((mode(V2DI)));

/* 0xFF in each byte that is zero in the value. */
static inline u128 zeroBytes(u128 value)
{
    /* matching device: name the hardware zero register so both byte tests share it without a copy. */
    register v16qi zero asm("$0");
    return (u128)__builtin_mips5900_pceqb((v16qi)value, zero);
}

/* Compares only the bytes that the pattern sets. */
static inline bool headMatches(u128 value, u128 pattern)
{
    u128 mask = zeroBytes(zeroBytes(pattern));
    u128 head;
    v4si eq;
    s32 same;
    /* matching device: an asm input costs no latency, which places the pattern load after its address. */
    asm("pand %0,%1,%2" : "=r"(head) : "r"(value), "r"(mask));
    /* matching device: as above. */
    asm("pceqw %0,%1,%2" : "=r"(eq) : "r"(head), "r"(pattern));
    /* matching device: reduce the packed words with the inverted halfword mask. */
    asm("ppach %0,$0,%1\n\tnot %0,%0\n\tsltiu %0,%0,1" : "=r"(same) : "r"(eq));
    return same;
}

/* True when the key begins with the pattern. */
static inline bool startsWith(const Name &key, Name pattern)
{
    return headMatches(key.a, pattern.a) && func_0044BDD8(key.b, pattern.b);
}

/* Creates the behaviour named by the key, or by the source object when no key is given. */
extern "C" void *func_0030D35C(const Name &name, const Source *source, void *owner, s32 a, s32 b, s32 c)
{
    Name key = name.empty() ? source->name : name;
    if (key.empty() || key == D_007058B0)
        return func_0030CACC(owner, a, b, c, 0);
    if (key == D_007058D0)
        return func_00312A34(owner, a);
    if (key == D_007058F0)
        return func_0030CD90(owner, a, b, c, 0);
    if (key == D_00705910)
        return func_0030CD90(owner, a, b, c, 1);
    if (key == D_00705930)
        return func_0030CB88(owner, b, c, 0);
    if (key.matches(D_00705950))
        return func_0030CB88(owner, b, c, 1);
    if (key == D_00705970)
        return func_0030CED8(owner);
    if (key == D_00705990)
        return func_0030CD1C(owner, a, b, c);
    if (startsWith(key, D_007059B0)) {
        Name part = Octaword_fromText(key.suffix());
        return func_0030CC24(owner, part, a, b, c);
    }
    if (key.matches(D_007059D0))
        return func_0030CE10(owner, a);
    if (key == D_007059F0)
        return func_0030CACC(owner, a, b, c, 4);
    if (key == D_00705A10)
        return func_0030D078(owner, a, c);
    if (key == D_00705A30)
        return func_003126A4(owner, a, b, c);
    if (key == D_00705A50)
        return func_003129D0(owner, a, c);
    if (key == D_00705A70)
        return func_003157D0(owner, b);
    if (key == D_00705A90)
        return func_003158E4(owner, b);
    if (key == D_00705AB0)
        return func_00315940(owner, a);
    if (key == D_00705AD0)
        return func_0031587C(owner, b, c);
    if (key == D_00705AF0)
        return func_0031582C(owner);
    if (key == D_00705B10)
        return func_0030CFA0(owner, b);
    if (key == D_00705B30)
        return func_00312908(owner, a, b);
    if (key == D_00705B50)
        return func_003160E0(owner, 0, 0, a, b, c);
    if (key == D_00705B70)
        return func_003160E0(owner, 0, 1, a, b, c);
    if (key == D_00705B90)
        return func_003160E0(owner, 1, 0, a, b, c);
    if (key == D_00705BB0)
        return func_003160E0(owner, 1, 1, a, b, c);
    if (key == D_00705BD0)
        return func_0030CF1C(owner, 0, a, b, c);
    if (key == D_00705BF0)
        return func_0030CF1C(owner, 1, a, b, c);
    if (key == D_00705C10)
        return func_0030CE64(owner, a, b, c);
    if (key == D_00705C30)
        return func_00316CEC(owner, b, c);
    if (key == D_00705C50)
        return func_0031296C(owner, a, c);
    if (key == D_00705C70)
        return func_0030CACC(owner, a, b, c, 3);
    if (key == D_00705C90)
        return func_0030CCA8(owner, a, b, c);
    return func_0030CB50(owner);
}
