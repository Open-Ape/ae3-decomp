// func_003648AC: splits a 32-byte name into a stem and a variant at '_', refreshes the current selection, then maps the
// variant to a suffixed key and switches the active entry of the table at D_00744D18. String and container shapes
// follow GCC 3.2 libstdc++. Names are inferred from the calls.
#include "common.h"

/* The allocator lifetime and string representation follow the constructor and release calls. */
struct Alloc { Alloc() {} char pad; } __attribute__((aligned(16)));
struct Rep {
    u32 len, cap;
    s32 ref;
    bool shared() const { return ref > 0; }
    char *data() { return (char *)(this + 1); }
    char *copy() { ref++; return data(); }
};
struct Str;

extern "C" {
extern Rep D_00772900;
extern const u32 D_0072BFB0;
extern const char D_0072BFB4;
extern const char D_00714680[], D_007147C0[];
u32 strlen(const char *) throw();
void *memcpy(void *, const void *, u32) throw();
void *memmove(void *, const void *, u32) throw();
void free(void *) throw();
void _ZSt20__throw_length_errorPKc(const char *) throw();
void _ZSt20__throw_out_of_rangePKc(const char *) throw();
void func_00627128(Str *, const char *, const Alloc &) throw();
void func_00626FB0(Str *, const Str &) throw();
void func_00626D48(Rep *, const Alloc &) throw();
void func_00626C70(const Alloc *) throw();
void func_00626C68(Str *) throw();
void func_006271F8(Str *) throw();
Str &func_00627718(Str *, const Str &) throw();
Str &func_00627248(Str *, const char *, u32) throw();
Str &func_0049C0A4(Str *, char *, char *, const char *, const char *) throw();
s32 func_00627E60(const Str *, const Str &) throw();
}

struct Less { bool operator()(const char *a, const char *b) const { return a < b; } };

struct Str {
    char *p;
    Str()
    {
        Alloc a;
        p = D_00772900.copy();
        func_00626C70(&a);
    }
    Str(const char *s, const Alloc &a = Alloc()) { func_00627128(this, s, a); }
    Str(const Str &s) { func_00626FB0(this, s); }
    ~Str()
    {
        Alloc a;
        func_00626D48(rep(), a);
        func_00626C70(&a);
        func_00626C68(this);
    }
    Rep *rep() const { return &((Rep *)p)[-1]; }
    u32 size() const { return rep()->len; }
    const char *c_str() const
    {
        const char &zero = D_0072BFB4;
        p[size()] = zero;
        return p;
    }
    Str &operator=(const Str &s) { return func_00627718(this, s); }
    Str &operator=(const char *s) { return assign(s, strlen(s)); }
    Str &operator+=(const char *s) { return func_00627248(this, s, strlen(s)); }
    /* matching device: keep the in-place assignment in the caller. */
    __attribute__((always_inline)) Str &assign(const char *s, u32 n)
    {
        if (n > D_0072BFB0)
            _ZSt20__throw_length_errorPKc(D_00714680);
        if (rep()->shared() || Less()(s, p) || Less()(p + size(), s))
            /* matching device: add the length first for the operand order of the end pointer. */
            return func_0049C0A4(this, p, p + size(), s, (const char *)(n + (u32)s));
        const u32 pos = s - p;
        if (pos >= n)
            memcpy(p, s, n);
        else if (pos)
            memmove(p, s, n);
        rep()->len = n;
        p[n] = D_0072BFB4;
        return *this;
    }
} __attribute__((aligned(16)));

inline bool operator==(const Str &a, const Str &b) { return func_00627E60(&a, b) == 0; }
inline bool operator!=(const Str &a, const Str &b) { return func_00627E60(&a, b) != 0; }

/* One-word vector element: the string without its automatic alignment. */
struct Item { char *p; };

struct Parts {
    Item *first, *last, *limit;
    u32 size() const { return last - first; }
    Str &at(u32 n)
    {
        if (n >= size())
            _ZSt20__throw_out_of_rangePKc(D_007147C0);
        return (Str &)first[n];
    }
    static void release(Item *items, s32 count)
    {
        if (count)
            free(items);
    }
    ~Parts()
    {
        Item *end = last;
        for (Item *i = first; i != end; ++i)
            func_006271F8((Str *)i);
        release(first, limit - first);
    }
};

struct Name {
    s128 a, b;
    bool operator==(const Name &o) const;
};

static inline s32 Eq128(s128 a, s128 b)
{
    typedef int v4si __attribute__((vector_size(16)));
    v4si eq = __builtin_mips5900_pceqw((v4si)a, (v4si)b);
    s32 r;
    /* matching device: reduce the four word comparisons to one flag. */
    asm("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(r) : "r"(eq));
    return r;
}
inline bool Name::operator==(const Name &o) const { return Eq128(a, o.a) && Eq128(b, o.b); }

/* Partial map and entry layouts inferred from the lookup and activation calls. */
struct Entry {
    char *name;
    u8 pad4[0xC];
    bool active;
};
struct Iter {
    void *node;
    Iter(void *n) : node(n) {}
    Iter(const Iter &i) : node(i.node) {}
};
struct Map {
    void *header;
    Iter end() { return Iter(header); }
};
inline bool operator!=(const Iter &a, const Iter &b) { return a.node != b.node; }

extern "C" {
extern const char D_00714660[], D_00714670[], D_00714698[], D_007146A0[], D_007146B0[], D_007146B8[];
extern const char D_007146C8[], D_007146D0[], D_007146E0[], D_007146E8[], D_007146F8[], D_00714700[];
extern const char D_00714710[], D_00714718[], D_00714728[], D_00714738[], D_00714748[], D_00714758[];
extern const char D_00714768[], D_00714770[], D_00714780[], D_00714790[], D_00714798[], D_007147A0[];
extern const char D_007147A8[], D_007147B0[];
extern void *D_00697D4C;
extern Map D_00744D18;
extern Str D_00744D48, D_00744D68;
Name Octaword_fromText(const char *) throw();
Parts func_001F28C4(Str, s32) throw();
void func_0036602C() throw();
void func_003645D8() throw();
void func_003643F0(Str) throw();
void func_00364108() throw();
void func_003FF9B8() throw();
Iter func_005B6C00(Map *, const Str &) throw();
Entry *&func_005B71DC(Map *, const Str &) throw();
void func_0035B9D4(void *, const char *) throw();
void func_005B70AC(Entry *, s32, s32) throw();
void func_003648AC(Name name);
}

static inline void Stop(Entry *entry)
{
    entry->active = false;
    func_0035B9D4(D_00697D4C, ((Str *)entry)->c_str());
}

void func_003648AC(Name name)
{
    Str stem;
    Str variant;
    func_0036602C();
    if (name == Octaword_fromText(D_00714660)) {
        stem = D_00714670;
        variant = Str((const char *)&name);
    } else {
        stem = Str((const char *)&name);
        variant = func_001F28C4(stem, '_').at(0);
    }
    if (D_00744D68 != variant)
        func_003645D8();
    func_003643F0(stem);
    func_00364108();
    if (D_00744D68 != variant) {
        func_003FF9B8();
        Str key(variant);
        if (variant == Str(D_00714698))
            key += D_007146A0;
        else if (variant == Str(D_007146B0))
            key += D_007146B8;
        else if (variant == Str(D_007146C8))
            key += D_007146D0;
        else if (variant == Str(D_007146E0))
            key += D_007146E8;
        else if (variant == Str(D_007146F8))
            key += D_00714700;
        else if (variant == Str(D_00714710))
            key += D_00714718;
        else if (variant == Str(D_00714728))
            key += D_00714738;
        else if (variant == Str(D_00714748))
            key += D_00714758;
        else if (variant == Str(D_00714768))
            key += D_00714770;
        else if (variant == Str(D_00714780))
            key += D_00714770;
        else if (variant == Str(D_00714790))
            key += D_00714798;
        else if (variant == Str(D_007147A0))
            key += D_007147A0;
        else if (variant == Str(D_007147A8))
            key += D_007147B0;

        if (func_005B6C00(&D_00744D18, key) != D_00744D18.end()) {
            if (D_00744D48.size() != 0)
                Stop(func_005B71DC(&D_00744D18, D_00744D48));
            D_00744D48 = key;
            func_005B70AC(func_005B71DC(&D_00744D18, key), 0, 0);
        } else if (D_00744D48.size() != 0) {
            Stop(func_005B71DC(&D_00744D18, D_00744D48));
        }
        D_00744D68 = variant;
    }
}
